/*
 * C++ validation runner used by the Python oracle package.
 *
 * Contract:
 *   exit 0   -> CORRECT
 *   exit 1   -> INCORRECT
 *   exit 255 -> INCOMPLETE
 */

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/wait.h>
#include <unistd.h>

namespace oracle {

enum class ParseResult { Correct, Incorrect, Incomplete };

struct OracleDetails {
    ParseResult result = ParseResult::Incorrect;
    bool valid = false;
    bool invalid = true;
    bool incomplete = false;
    int exit_code = -1;
    int signal = 0;
    std::string command;
    std::string temp_file;
};

static std::string shell_quote(const std::string& value) {
    std::string out = "'";
    for (char c : value) {
        if (c == '\'') {
            out += "'\\''";
        } else {
            out += c;
        }
    }
    out += "'";
    return out;
}

static std::string json_escape(const std::string& value) {
    std::string out;
    for (unsigned char c : value) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char buf[7];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", c);
                    out += buf;
                } else {
                    out += static_cast<char>(c);
                }
        }
    }
    return out;
}

static std::string make_temp_file(const std::string& suffix) {
    std::string pattern = "/tmp/oracle_inputXXXXXX";
    std::string mutable_pattern = pattern;
    mutable_pattern.push_back('\0');

    int fd = mkstemp(mutable_pattern.data());
    if (fd == -1) {
        throw std::runtime_error(std::string("mkstemp failed: ") + std::strerror(errno));
    }
    close(fd);

    std::string path = mutable_pattern.data();
    if (!suffix.empty()) {
        std::string final_path = path + (suffix[0] == '.' ? suffix : "." + suffix);
        if (std::rename(path.c_str(), final_path.c_str()) != 0) {
            std::remove(path.c_str());
            throw std::runtime_error(std::string("rename failed: ") + std::strerror(errno));
        }
        path = final_path;
    }
    return path;
}

static ParseResult classify_status(int status, int& exit_code, int& signal) {
    exit_code = -1;
    signal = 0;

    if (status == -1) {
        return ParseResult::Incorrect;
    }
    if (WIFEXITED(status)) {
        exit_code = WEXITSTATUS(status);
        if (exit_code == 0) return ParseResult::Correct;
        if (exit_code == 255) return ParseResult::Incomplete;
        return ParseResult::Incorrect;
    }
    if (WIFSIGNALED(status)) {
        signal = WTERMSIG(status);
    }
    return ParseResult::Incorrect;
}

OracleDetails run_oracle_on_file(const std::string& validator_command,
                                 const std::string& input_path) {
    OracleDetails details;
    details.command = validator_command + " " + shell_quote(input_path) + " > /dev/null 2>&1";

    int status = std::system(details.command.c_str());
    int exit_code = -1;
    int signal = 0;
    details.result = classify_status(status, exit_code, signal);
    details.exit_code = exit_code;
    details.signal = signal;
    details.valid = details.result == ParseResult::Correct;
    details.incomplete = details.result == ParseResult::Incomplete;
    details.invalid = details.result == ParseResult::Incorrect;
    return details;
}

OracleDetails run_oracle_on_text(const std::string& validator_command,
                                 const std::string& candidate,
                                 const std::string& suffix = "") {
    std::string temp_file = make_temp_file(suffix);
    {
        std::ofstream out(temp_file, std::ios::binary | std::ios::trunc);
        if (!out) {
            std::remove(temp_file.c_str());
            throw std::runtime_error("could not open temp file for writing");
        }
        out << candidate;
    }

    OracleDetails details = run_oracle_on_file(validator_command, temp_file);
    details.temp_file = temp_file;
    std::remove(temp_file.c_str());
    return details;
}

static const char* to_string(ParseResult result) {
    switch (result) {
        case ParseResult::Correct: return "CORRECT";
        case ParseResult::Incomplete: return "INCOMPLETE";
        case ParseResult::Incorrect: return "INCORRECT";
    }
    return "INCORRECT";
}

static void print_json(const OracleDetails& details) {
    std::cout << "{"
              << "\"result\":\"" << to_string(details.result) << "\"," 
              << "\"valid\":" << (details.valid ? "true" : "false") << ","
              << "\"invalid\":" << (details.invalid ? "true" : "false") << ","
              << "\"incomplete\":" << (details.incomplete ? "true" : "false") << ","
              << "\"exit_code\":" << details.exit_code << ","
              << "\"signal\":" << details.signal << ","
              << "\"command\":\"" << json_escape(details.command) << "\""
              << "}\n";
}

}  // namespace oracle

#ifndef ORACLE_LIBRARY_ONLY
static std::string read_stdin() {
    std::ostringstream buffer;
    buffer << std::cin.rdbuf();
    return buffer.str();
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0]
                  << " <validator-command> [candidate-text-or-path] [--stdin] [--path] [--suffix .ext] [--mode valid|invalid|status|json]\n";
        return 2;
    }

    std::string validator_command = argv[1];
    std::string candidate;
    bool candidate_is_path = false;
    bool candidate_from_stdin = false;
    std::string suffix;
    std::string mode = "json";

    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--stdin") {
            candidate_from_stdin = true;
        } else if (arg == "--path") {
            candidate_is_path = true;
        } else if (arg == "--suffix" && i + 1 < argc) {
            suffix = argv[++i];
        } else if (arg == "--mode" && i + 1 < argc) {
            mode = argv[++i];
        } else if (candidate.empty()) {
            candidate = arg;
        } else {
            std::cerr << "Unknown or duplicate argument: " << arg << "\n";
            return 2;
        }
    }

    if (candidate_from_stdin) {
        candidate = read_stdin();
    }
    if (candidate.empty() && !candidate_from_stdin) {
        std::cerr << "candidate text/path is required unless --stdin is set\n";
        return 2;
    }

    oracle::OracleDetails details = candidate_is_path
        ? oracle::run_oracle_on_file(validator_command, candidate)
        : oracle::run_oracle_on_text(validator_command, candidate, suffix);

    if (mode == "valid") {
        std::cout << (details.valid ? "true" : "false") << "\n";
    } else if (mode == "invalid") {
        std::cout << (details.invalid ? "true" : "false") << "\n";
    } else if (mode == "status") {
        std::cout << oracle::to_string(details.result) << "\n";
    } else if (mode == "json") {
        oracle::print_json(details);
    } else {
        std::cerr << "Unsupported mode: " << mode << "\n";
        return 2;
    }
    return 0;
}
#endif
