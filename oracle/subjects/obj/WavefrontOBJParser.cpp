
// Generated from WavefrontOBJ.g4 by ANTLR 4.7.2


#include "WavefrontOBJListener.h"

#include "WavefrontOBJParser.h"


using namespace antlrcpp;
using namespace antlr4;

WavefrontOBJParser::WavefrontOBJParser(TokenStream *input) : Parser(input) {
  _interpreter = new atn::ParserATNSimulator(this, _atn, _decisionToDFA, _sharedContextCache);
}

WavefrontOBJParser::~WavefrontOBJParser() {
  delete _interpreter;
}

std::string WavefrontOBJParser::getGrammarFileName() const {
  return "WavefrontOBJ.g4";
}

const std::vector<std::string>& WavefrontOBJParser::getRuleNames() const {
  return _ruleNames;
}

dfa::Vocabulary& WavefrontOBJParser::getVocabulary() const {
  return _vocabulary;
}


//----------------- Start_Context ------------------------------------------------------------------

WavefrontOBJParser::Start_Context::Start_Context(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Start_Context::NL() {
  return getTokens(WavefrontOBJParser::NL);
}

tree::TerminalNode* WavefrontOBJParser::Start_Context::NL(size_t i) {
  return getToken(WavefrontOBJParser::NL, i);
}

std::vector<WavefrontOBJParser::StatementContext *> WavefrontOBJParser::Start_Context::statement() {
  return getRuleContexts<WavefrontOBJParser::StatementContext>();
}

WavefrontOBJParser::StatementContext* WavefrontOBJParser::Start_Context::statement(size_t i) {
  return getRuleContext<WavefrontOBJParser::StatementContext>(i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Start_Context::EOF() {
  return getTokens(WavefrontOBJParser::EOF);
}

tree::TerminalNode* WavefrontOBJParser::Start_Context::EOF(size_t i) {
  return getToken(WavefrontOBJParser::EOF, i);
}


size_t WavefrontOBJParser::Start_Context::getRuleIndex() const {
  return WavefrontOBJParser::RuleStart_;
}

void WavefrontOBJParser::Start_Context::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStart_(this);
}

void WavefrontOBJParser::Start_Context::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStart_(this);
}

WavefrontOBJParser::Start_Context* WavefrontOBJParser::start_() {
  Start_Context *_localctx = _tracker.createInstance<Start_Context>(_ctx, getState());
  enterRule(_localctx, 0, WavefrontOBJParser::RuleStart_);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(89);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == WavefrontOBJParser::NL) {
      setState(86);
      match(WavefrontOBJParser::NL);
      setState(91);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(101); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(92);
      statement();
      setState(99);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case WavefrontOBJParser::NL: {
          setState(94); 
          _errHandler->sync(this);
          _la = _input->LA(1);
          do {
            setState(93);
            match(WavefrontOBJParser::NL);
            setState(96); 
            _errHandler->sync(this);
            _la = _input->LA(1);
          } while (_la == WavefrontOBJParser::NL);
          break;
        }

        case WavefrontOBJParser::EOF: {
          setState(98);
          match(WavefrontOBJParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      setState(103); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << WavefrontOBJParser::T__1)
      | (1ULL << WavefrontOBJParser::T__2)
      | (1ULL << WavefrontOBJParser::T__3)
      | (1ULL << WavefrontOBJParser::T__4)
      | (1ULL << WavefrontOBJParser::T__5)
      | (1ULL << WavefrontOBJParser::T__12)
      | (1ULL << WavefrontOBJParser::T__13)
      | (1ULL << WavefrontOBJParser::T__15)
      | (1ULL << WavefrontOBJParser::T__16)
      | (1ULL << WavefrontOBJParser::T__17)
      | (1ULL << WavefrontOBJParser::T__18)
      | (1ULL << WavefrontOBJParser::T__19)
      | (1ULL << WavefrontOBJParser::T__20)
      | (1ULL << WavefrontOBJParser::T__21)
      | (1ULL << WavefrontOBJParser::T__28)
      | (1ULL << WavefrontOBJParser::T__29)
      | (1ULL << WavefrontOBJParser::T__30)
      | (1ULL << WavefrontOBJParser::T__32)
      | (1ULL << WavefrontOBJParser::T__33)
      | (1ULL << WavefrontOBJParser::T__34)
      | (1ULL << WavefrontOBJParser::T__36)
      | (1ULL << WavefrontOBJParser::T__37)
      | (1ULL << WavefrontOBJParser::T__38)
      | (1ULL << WavefrontOBJParser::T__39)
      | (1ULL << WavefrontOBJParser::T__40)
      | (1ULL << WavefrontOBJParser::T__41)
      | (1ULL << WavefrontOBJParser::T__42)
      | (1ULL << WavefrontOBJParser::T__43)
      | (1ULL << WavefrontOBJParser::T__44)
      | (1ULL << WavefrontOBJParser::T__45)
      | (1ULL << WavefrontOBJParser::T__48)
      | (1ULL << WavefrontOBJParser::FILENAME))) != 0));
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StatementContext ------------------------------------------------------------------

WavefrontOBJParser::StatementContext::StatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

WavefrontOBJParser::CallContext* WavefrontOBJParser::StatementContext::call() {
  return getRuleContext<WavefrontOBJParser::CallContext>(0);
}

WavefrontOBJParser::CshContext* WavefrontOBJParser::StatementContext::csh() {
  return getRuleContext<WavefrontOBJParser::CshContext>(0);
}

WavefrontOBJParser::VertexContext* WavefrontOBJParser::StatementContext::vertex() {
  return getRuleContext<WavefrontOBJParser::VertexContext>(0);
}

WavefrontOBJParser::Vertex_normalContext* WavefrontOBJParser::StatementContext::vertex_normal() {
  return getRuleContext<WavefrontOBJParser::Vertex_normalContext>(0);
}

WavefrontOBJParser::Vertex_textureContext* WavefrontOBJParser::StatementContext::vertex_texture() {
  return getRuleContext<WavefrontOBJParser::Vertex_textureContext>(0);
}

WavefrontOBJParser::Vertex_parameterContext* WavefrontOBJParser::StatementContext::vertex_parameter() {
  return getRuleContext<WavefrontOBJParser::Vertex_parameterContext>(0);
}

WavefrontOBJParser::PointsContext* WavefrontOBJParser::StatementContext::points() {
  return getRuleContext<WavefrontOBJParser::PointsContext>(0);
}

WavefrontOBJParser::LinesContext* WavefrontOBJParser::StatementContext::lines() {
  return getRuleContext<WavefrontOBJParser::LinesContext>(0);
}

WavefrontOBJParser::FacesContext* WavefrontOBJParser::StatementContext::faces() {
  return getRuleContext<WavefrontOBJParser::FacesContext>(0);
}

WavefrontOBJParser::Curve_surface_typeContext* WavefrontOBJParser::StatementContext::curve_surface_type() {
  return getRuleContext<WavefrontOBJParser::Curve_surface_typeContext>(0);
}

WavefrontOBJParser::DegreeContext* WavefrontOBJParser::StatementContext::degree() {
  return getRuleContext<WavefrontOBJParser::DegreeContext>(0);
}

WavefrontOBJParser::Basis_matrixContext* WavefrontOBJParser::StatementContext::basis_matrix() {
  return getRuleContext<WavefrontOBJParser::Basis_matrixContext>(0);
}

WavefrontOBJParser::StepContext* WavefrontOBJParser::StatementContext::step() {
  return getRuleContext<WavefrontOBJParser::StepContext>(0);
}

WavefrontOBJParser::Free_form_surfaceContext* WavefrontOBJParser::StatementContext::free_form_surface() {
  return getRuleContext<WavefrontOBJParser::Free_form_surfaceContext>(0);
}

WavefrontOBJParser::ConnectivityContext* WavefrontOBJParser::StatementContext::connectivity() {
  return getRuleContext<WavefrontOBJParser::ConnectivityContext>(0);
}

WavefrontOBJParser::GroupContext* WavefrontOBJParser::StatementContext::group() {
  return getRuleContext<WavefrontOBJParser::GroupContext>(0);
}

WavefrontOBJParser::Smoothing_groupContext* WavefrontOBJParser::StatementContext::smoothing_group() {
  return getRuleContext<WavefrontOBJParser::Smoothing_groupContext>(0);
}

WavefrontOBJParser::Merging_groupContext* WavefrontOBJParser::StatementContext::merging_group() {
  return getRuleContext<WavefrontOBJParser::Merging_groupContext>(0);
}

WavefrontOBJParser::Object_nameContext* WavefrontOBJParser::StatementContext::object_name() {
  return getRuleContext<WavefrontOBJParser::Object_nameContext>(0);
}

WavefrontOBJParser::BevelContext* WavefrontOBJParser::StatementContext::bevel() {
  return getRuleContext<WavefrontOBJParser::BevelContext>(0);
}

WavefrontOBJParser::Color_interpolationContext* WavefrontOBJParser::StatementContext::color_interpolation() {
  return getRuleContext<WavefrontOBJParser::Color_interpolationContext>(0);
}

WavefrontOBJParser::Dissolve_interpolationContext* WavefrontOBJParser::StatementContext::dissolve_interpolation() {
  return getRuleContext<WavefrontOBJParser::Dissolve_interpolationContext>(0);
}

WavefrontOBJParser::Level_of_detailContext* WavefrontOBJParser::StatementContext::level_of_detail() {
  return getRuleContext<WavefrontOBJParser::Level_of_detailContext>(0);
}

WavefrontOBJParser::Map_libraryContext* WavefrontOBJParser::StatementContext::map_library() {
  return getRuleContext<WavefrontOBJParser::Map_libraryContext>(0);
}

WavefrontOBJParser::Use_mapContext* WavefrontOBJParser::StatementContext::use_map() {
  return getRuleContext<WavefrontOBJParser::Use_mapContext>(0);
}

WavefrontOBJParser::Material_libraryContext* WavefrontOBJParser::StatementContext::material_library() {
  return getRuleContext<WavefrontOBJParser::Material_libraryContext>(0);
}

WavefrontOBJParser::Use_materialContext* WavefrontOBJParser::StatementContext::use_material() {
  return getRuleContext<WavefrontOBJParser::Use_materialContext>(0);
}

WavefrontOBJParser::Shadow_objectContext* WavefrontOBJParser::StatementContext::shadow_object() {
  return getRuleContext<WavefrontOBJParser::Shadow_objectContext>(0);
}

WavefrontOBJParser::Trace_objectContext* WavefrontOBJParser::StatementContext::trace_object() {
  return getRuleContext<WavefrontOBJParser::Trace_objectContext>(0);
}

WavefrontOBJParser::Curve_approximation_techniqueContext* WavefrontOBJParser::StatementContext::curve_approximation_technique() {
  return getRuleContext<WavefrontOBJParser::Curve_approximation_techniqueContext>(0);
}

WavefrontOBJParser::Surface_approximation_techniqueContext* WavefrontOBJParser::StatementContext::surface_approximation_technique() {
  return getRuleContext<WavefrontOBJParser::Surface_approximation_techniqueContext>(0);
}


size_t WavefrontOBJParser::StatementContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleStatement;
}

void WavefrontOBJParser::StatementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatement(this);
}

void WavefrontOBJParser::StatementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatement(this);
}

WavefrontOBJParser::StatementContext* WavefrontOBJParser::statement() {
  StatementContext *_localctx = _tracker.createInstance<StatementContext>(_ctx, getState());
  enterRule(_localctx, 2, WavefrontOBJParser::RuleStatement);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(136);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 4, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(105);
      call();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(106);
      csh();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(107);
      vertex();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(108);
      vertex_normal();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(109);
      vertex_texture();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(110);
      vertex_parameter();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(111);
      points();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(112);
      lines();
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(113);
      faces();
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(114);
      curve_surface_type();
      break;
    }

    case 11: {
      enterOuterAlt(_localctx, 11);
      setState(115);
      degree();
      break;
    }

    case 12: {
      enterOuterAlt(_localctx, 12);
      setState(116);
      basis_matrix();
      break;
    }

    case 13: {
      enterOuterAlt(_localctx, 13);
      setState(117);
      step();
      break;
    }

    case 14: {
      enterOuterAlt(_localctx, 14);
      setState(118);
      free_form_surface();
      break;
    }

    case 15: {
      enterOuterAlt(_localctx, 15);
      setState(119);
      connectivity();
      break;
    }

    case 16: {
      enterOuterAlt(_localctx, 16);
      setState(120);
      group();
      break;
    }

    case 17: {
      enterOuterAlt(_localctx, 17);
      setState(121);
      smoothing_group();
      break;
    }

    case 18: {
      enterOuterAlt(_localctx, 18);
      setState(122);
      merging_group();
      break;
    }

    case 19: {
      enterOuterAlt(_localctx, 19);
      setState(123);
      object_name();
      break;
    }

    case 20: {
      enterOuterAlt(_localctx, 20);
      setState(124);
      bevel();
      break;
    }

    case 21: {
      enterOuterAlt(_localctx, 21);
      setState(125);
      color_interpolation();
      break;
    }

    case 22: {
      enterOuterAlt(_localctx, 22);
      setState(126);
      dissolve_interpolation();
      break;
    }

    case 23: {
      enterOuterAlt(_localctx, 23);
      setState(127);
      level_of_detail();
      break;
    }

    case 24: {
      enterOuterAlt(_localctx, 24);
      setState(128);
      map_library();
      break;
    }

    case 25: {
      enterOuterAlt(_localctx, 25);
      setState(129);
      use_map();
      break;
    }

    case 26: {
      enterOuterAlt(_localctx, 26);
      setState(130);
      material_library();
      break;
    }

    case 27: {
      enterOuterAlt(_localctx, 27);
      setState(131);
      use_material();
      break;
    }

    case 28: {
      enterOuterAlt(_localctx, 28);
      setState(132);
      shadow_object();
      break;
    }

    case 29: {
      enterOuterAlt(_localctx, 29);
      setState(133);
      trace_object();
      break;
    }

    case 30: {
      enterOuterAlt(_localctx, 30);
      setState(134);
      curve_approximation_technique();
      break;
    }

    case 31: {
      enterOuterAlt(_localctx, 31);
      setState(135);
      surface_approximation_technique();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CallContext ------------------------------------------------------------------

WavefrontOBJParser::CallContext::CallContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::CallContext::FILENAME() {
  return getToken(WavefrontOBJParser::FILENAME, 0);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::CallContext::NON_WS() {
  return getTokens(WavefrontOBJParser::NON_WS);
}

tree::TerminalNode* WavefrontOBJParser::CallContext::NON_WS(size_t i) {
  return getToken(WavefrontOBJParser::NON_WS, i);
}


size_t WavefrontOBJParser::CallContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleCall;
}

void WavefrontOBJParser::CallContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCall(this);
}

void WavefrontOBJParser::CallContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCall(this);
}

WavefrontOBJParser::CallContext* WavefrontOBJParser::call() {
  CallContext *_localctx = _tracker.createInstance<CallContext>(_ctx, getState());
  enterRule(_localctx, 4, WavefrontOBJParser::RuleCall);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(138);
    dynamic_cast<CallContext *>(_localctx)->filename = match(WavefrontOBJParser::FILENAME);
    setState(142);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == WavefrontOBJParser::NON_WS) {
      setState(139);
      dynamic_cast<CallContext *>(_localctx)->args = match(WavefrontOBJParser::NON_WS);
      setState(144);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CshContext ------------------------------------------------------------------

WavefrontOBJParser::CshContext::CshContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::CshContext::FILENAME() {
  return getToken(WavefrontOBJParser::FILENAME, 0);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::CshContext::NON_WS() {
  return getTokens(WavefrontOBJParser::NON_WS);
}

tree::TerminalNode* WavefrontOBJParser::CshContext::NON_WS(size_t i) {
  return getToken(WavefrontOBJParser::NON_WS, i);
}


size_t WavefrontOBJParser::CshContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleCsh;
}

void WavefrontOBJParser::CshContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCsh(this);
}

void WavefrontOBJParser::CshContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCsh(this);
}

WavefrontOBJParser::CshContext* WavefrontOBJParser::csh() {
  CshContext *_localctx = _tracker.createInstance<CshContext>(_ctx, getState());
  enterRule(_localctx, 6, WavefrontOBJParser::RuleCsh);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(145);
    dynamic_cast<CshContext *>(_localctx)->command = match(WavefrontOBJParser::FILENAME);
    setState(147);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == WavefrontOBJParser::T__0) {
      setState(146);
      match(WavefrontOBJParser::T__0);
    }
    setState(152);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == WavefrontOBJParser::NON_WS) {
      setState(149);
      dynamic_cast<CshContext *>(_localctx)->args = match(WavefrontOBJParser::NON_WS);
      setState(154);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- VertexContext ------------------------------------------------------------------

WavefrontOBJParser::VertexContext::VertexContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::VertexContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::VertexContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::VertexContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleVertex;
}

void WavefrontOBJParser::VertexContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVertex(this);
}

void WavefrontOBJParser::VertexContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVertex(this);
}

WavefrontOBJParser::VertexContext* WavefrontOBJParser::vertex() {
  VertexContext *_localctx = _tracker.createInstance<VertexContext>(_ctx, getState());
  enterRule(_localctx, 8, WavefrontOBJParser::RuleVertex);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(155);
    match(WavefrontOBJParser::T__1);
    setState(156);
    dynamic_cast<VertexContext *>(_localctx)->x = decimal();
    setState(157);
    dynamic_cast<VertexContext *>(_localctx)->y = decimal();
    setState(158);
    dynamic_cast<VertexContext *>(_localctx)->z = decimal();
    setState(160);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL) {
      setState(159);
      dynamic_cast<VertexContext *>(_localctx)->w = decimal();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Vertex_parameterContext ------------------------------------------------------------------

WavefrontOBJParser::Vertex_parameterContext::Vertex_parameterContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Vertex_parameterContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Vertex_parameterContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::Vertex_parameterContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleVertex_parameter;
}

void WavefrontOBJParser::Vertex_parameterContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVertex_parameter(this);
}

void WavefrontOBJParser::Vertex_parameterContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVertex_parameter(this);
}

WavefrontOBJParser::Vertex_parameterContext* WavefrontOBJParser::vertex_parameter() {
  Vertex_parameterContext *_localctx = _tracker.createInstance<Vertex_parameterContext>(_ctx, getState());
  enterRule(_localctx, 10, WavefrontOBJParser::RuleVertex_parameter);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(162);
    match(WavefrontOBJParser::T__2);
    setState(163);
    dynamic_cast<Vertex_parameterContext *>(_localctx)->u = decimal();
    setState(165);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 9, _ctx)) {
    case 1: {
      setState(164);
      dynamic_cast<Vertex_parameterContext *>(_localctx)->v = decimal();
      break;
    }

    }
    setState(168);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL) {
      setState(167);
      dynamic_cast<Vertex_parameterContext *>(_localctx)->w = decimal();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Vertex_normalContext ------------------------------------------------------------------

WavefrontOBJParser::Vertex_normalContext::Vertex_normalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Vertex_normalContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Vertex_normalContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::Vertex_normalContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleVertex_normal;
}

void WavefrontOBJParser::Vertex_normalContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVertex_normal(this);
}

void WavefrontOBJParser::Vertex_normalContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVertex_normal(this);
}

WavefrontOBJParser::Vertex_normalContext* WavefrontOBJParser::vertex_normal() {
  Vertex_normalContext *_localctx = _tracker.createInstance<Vertex_normalContext>(_ctx, getState());
  enterRule(_localctx, 12, WavefrontOBJParser::RuleVertex_normal);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(170);
    match(WavefrontOBJParser::T__3);
    setState(171);
    dynamic_cast<Vertex_normalContext *>(_localctx)->x = decimal();
    setState(172);
    dynamic_cast<Vertex_normalContext *>(_localctx)->y = decimal();
    setState(173);
    dynamic_cast<Vertex_normalContext *>(_localctx)->z = decimal();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Vertex_textureContext ------------------------------------------------------------------

WavefrontOBJParser::Vertex_textureContext::Vertex_textureContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Vertex_textureContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Vertex_textureContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::Vertex_textureContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleVertex_texture;
}

void WavefrontOBJParser::Vertex_textureContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVertex_texture(this);
}

void WavefrontOBJParser::Vertex_textureContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVertex_texture(this);
}

WavefrontOBJParser::Vertex_textureContext* WavefrontOBJParser::vertex_texture() {
  Vertex_textureContext *_localctx = _tracker.createInstance<Vertex_textureContext>(_ctx, getState());
  enterRule(_localctx, 14, WavefrontOBJParser::RuleVertex_texture);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(175);
    match(WavefrontOBJParser::T__4);
    setState(176);
    dynamic_cast<Vertex_textureContext *>(_localctx)->u = decimal();
    setState(178);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 11, _ctx)) {
    case 1: {
      setState(177);
      dynamic_cast<Vertex_textureContext *>(_localctx)->v = decimal();
      break;
    }

    }
    setState(181);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL) {
      setState(180);
      dynamic_cast<Vertex_textureContext *>(_localctx)->w = decimal();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Curve_surface_typeContext ------------------------------------------------------------------

WavefrontOBJParser::Curve_surface_typeContext::Curve_surface_typeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t WavefrontOBJParser::Curve_surface_typeContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleCurve_surface_type;
}

void WavefrontOBJParser::Curve_surface_typeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCurve_surface_type(this);
}

void WavefrontOBJParser::Curve_surface_typeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCurve_surface_type(this);
}

WavefrontOBJParser::Curve_surface_typeContext* WavefrontOBJParser::curve_surface_type() {
  Curve_surface_typeContext *_localctx = _tracker.createInstance<Curve_surface_typeContext>(_ctx, getState());
  enterRule(_localctx, 16, WavefrontOBJParser::RuleCurve_surface_type);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(183);
    match(WavefrontOBJParser::T__5);
    setState(185);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == WavefrontOBJParser::T__6) {
      setState(184);
      dynamic_cast<Curve_surface_typeContext *>(_localctx)->rational = match(WavefrontOBJParser::T__6);
    }
    setState(187);
    dynamic_cast<Curve_surface_typeContext *>(_localctx)->cstype = _input->LT(1);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << WavefrontOBJParser::T__7)
      | (1ULL << WavefrontOBJParser::T__8)
      | (1ULL << WavefrontOBJParser::T__9)
      | (1ULL << WavefrontOBJParser::T__10)
      | (1ULL << WavefrontOBJParser::T__11))) != 0))) {
      dynamic_cast<Curve_surface_typeContext *>(_localctx)->cstype = _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DegreeContext ------------------------------------------------------------------

WavefrontOBJParser::DegreeContext::DegreeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::DegreeContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::DegreeContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::DegreeContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleDegree;
}

void WavefrontOBJParser::DegreeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDegree(this);
}

void WavefrontOBJParser::DegreeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDegree(this);
}

WavefrontOBJParser::DegreeContext* WavefrontOBJParser::degree() {
  DegreeContext *_localctx = _tracker.createInstance<DegreeContext>(_ctx, getState());
  enterRule(_localctx, 18, WavefrontOBJParser::RuleDegree);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(189);
    match(WavefrontOBJParser::T__12);
    setState(190);
    dynamic_cast<DegreeContext *>(_localctx)->u = match(WavefrontOBJParser::INTEGER);
    setState(192);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == WavefrontOBJParser::INTEGER) {
      setState(191);
      dynamic_cast<DegreeContext *>(_localctx)->v = match(WavefrontOBJParser::INTEGER);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Basis_matrixContext ------------------------------------------------------------------

WavefrontOBJParser::Basis_matrixContext::Basis_matrixContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Basis_matrixContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Basis_matrixContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::Basis_matrixContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleBasis_matrix;
}

void WavefrontOBJParser::Basis_matrixContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBasis_matrix(this);
}

void WavefrontOBJParser::Basis_matrixContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBasis_matrix(this);
}

WavefrontOBJParser::Basis_matrixContext* WavefrontOBJParser::basis_matrix() {
  Basis_matrixContext *_localctx = _tracker.createInstance<Basis_matrixContext>(_ctx, getState());
  enterRule(_localctx, 20, WavefrontOBJParser::RuleBasis_matrix);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(194);
    match(WavefrontOBJParser::T__13);
    setState(195);
    _la = _input->LA(1);
    if (!(_la == WavefrontOBJParser::T__1

    || _la == WavefrontOBJParser::T__14)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(197); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(196);
      decimal();
      setState(199); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StepContext ------------------------------------------------------------------

WavefrontOBJParser::StepContext::StepContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::StepContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::StepContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::StepContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleStep;
}

void WavefrontOBJParser::StepContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStep(this);
}

void WavefrontOBJParser::StepContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStep(this);
}

WavefrontOBJParser::StepContext* WavefrontOBJParser::step() {
  StepContext *_localctx = _tracker.createInstance<StepContext>(_ctx, getState());
  enterRule(_localctx, 22, WavefrontOBJParser::RuleStep);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(201);
    match(WavefrontOBJParser::T__15);
    setState(202);
    dynamic_cast<StepContext *>(_localctx)->u = match(WavefrontOBJParser::INTEGER);
    setState(204);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == WavefrontOBJParser::INTEGER) {
      setState(203);
      dynamic_cast<StepContext *>(_localctx)->v = match(WavefrontOBJParser::INTEGER);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PointsContext ------------------------------------------------------------------

WavefrontOBJParser::PointsContext::PointsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::PointsContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::PointsContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::PointsContext::getRuleIndex() const {
  return WavefrontOBJParser::RulePoints;
}

void WavefrontOBJParser::PointsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPoints(this);
}

void WavefrontOBJParser::PointsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPoints(this);
}

WavefrontOBJParser::PointsContext* WavefrontOBJParser::points() {
  PointsContext *_localctx = _tracker.createInstance<PointsContext>(_ctx, getState());
  enterRule(_localctx, 24, WavefrontOBJParser::RulePoints);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(206);
    match(WavefrontOBJParser::T__16);
    setState(208); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(207);
      dynamic_cast<PointsContext *>(_localctx)->v = match(WavefrontOBJParser::INTEGER);
      setState(210); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- LinesContext ------------------------------------------------------------------

WavefrontOBJParser::LinesContext::LinesContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::LinesContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::LinesContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::LinesContext::INTEGER_PAIR() {
  return getTokens(WavefrontOBJParser::INTEGER_PAIR);
}

tree::TerminalNode* WavefrontOBJParser::LinesContext::INTEGER_PAIR(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER_PAIR, i);
}


size_t WavefrontOBJParser::LinesContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleLines;
}

void WavefrontOBJParser::LinesContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLines(this);
}

void WavefrontOBJParser::LinesContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLines(this);
}

WavefrontOBJParser::LinesContext* WavefrontOBJParser::lines() {
  LinesContext *_localctx = _tracker.createInstance<LinesContext>(_ctx, getState());
  enterRule(_localctx, 26, WavefrontOBJParser::RuleLines);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(212);
    match(WavefrontOBJParser::T__17);
    setState(214); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(213);
      dynamic_cast<LinesContext *>(_localctx)->v = _input->LT(1);
      _la = _input->LA(1);
      if (!(_la == WavefrontOBJParser::INTEGER_PAIR

      || _la == WavefrontOBJParser::INTEGER)) {
        dynamic_cast<LinesContext *>(_localctx)->v = _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(216); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER_PAIR

    || _la == WavefrontOBJParser::INTEGER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- FacesContext ------------------------------------------------------------------

WavefrontOBJParser::FacesContext::FacesContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::FacesContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::FacesContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::FacesContext::INTEGER_PAIR() {
  return getTokens(WavefrontOBJParser::INTEGER_PAIR);
}

tree::TerminalNode* WavefrontOBJParser::FacesContext::INTEGER_PAIR(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER_PAIR, i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::FacesContext::INTEGER_TRIPLET() {
  return getTokens(WavefrontOBJParser::INTEGER_TRIPLET);
}

tree::TerminalNode* WavefrontOBJParser::FacesContext::INTEGER_TRIPLET(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER_TRIPLET, i);
}


size_t WavefrontOBJParser::FacesContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleFaces;
}

void WavefrontOBJParser::FacesContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFaces(this);
}

void WavefrontOBJParser::FacesContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFaces(this);
}

WavefrontOBJParser::FacesContext* WavefrontOBJParser::faces() {
  FacesContext *_localctx = _tracker.createInstance<FacesContext>(_ctx, getState());
  enterRule(_localctx, 28, WavefrontOBJParser::RuleFaces);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(218);
    match(WavefrontOBJParser::T__18);
    setState(220); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(219);
      dynamic_cast<FacesContext *>(_localctx)->v = _input->LT(1);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << WavefrontOBJParser::INTEGER_PAIR)
        | (1ULL << WavefrontOBJParser::INTEGER_TRIPLET)
        | (1ULL << WavefrontOBJParser::INTEGER))) != 0))) {
        dynamic_cast<FacesContext *>(_localctx)->v = _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(222); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << WavefrontOBJParser::INTEGER_PAIR)
      | (1ULL << WavefrontOBJParser::INTEGER_TRIPLET)
      | (1ULL << WavefrontOBJParser::INTEGER))) != 0));
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Free_form_surfaceContext ------------------------------------------------------------------

WavefrontOBJParser::Free_form_surfaceContext::Free_form_surfaceContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

WavefrontOBJParser::EndContext* WavefrontOBJParser::Free_form_surfaceContext::end() {
  return getRuleContext<WavefrontOBJParser::EndContext>(0);
}

WavefrontOBJParser::CurveContext* WavefrontOBJParser::Free_form_surfaceContext::curve() {
  return getRuleContext<WavefrontOBJParser::CurveContext>(0);
}

WavefrontOBJParser::Curve2dContext* WavefrontOBJParser::Free_form_surfaceContext::curve2d() {
  return getRuleContext<WavefrontOBJParser::Curve2dContext>(0);
}

WavefrontOBJParser::SurfaceContext* WavefrontOBJParser::Free_form_surfaceContext::surface() {
  return getRuleContext<WavefrontOBJParser::SurfaceContext>(0);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Free_form_surfaceContext::NL() {
  return getTokens(WavefrontOBJParser::NL);
}

tree::TerminalNode* WavefrontOBJParser::Free_form_surfaceContext::NL(size_t i) {
  return getToken(WavefrontOBJParser::NL, i);
}

std::vector<WavefrontOBJParser::ParameterContext *> WavefrontOBJParser::Free_form_surfaceContext::parameter() {
  return getRuleContexts<WavefrontOBJParser::ParameterContext>();
}

WavefrontOBJParser::ParameterContext* WavefrontOBJParser::Free_form_surfaceContext::parameter(size_t i) {
  return getRuleContext<WavefrontOBJParser::ParameterContext>(i);
}

std::vector<WavefrontOBJParser::Outer_trimming_loopContext *> WavefrontOBJParser::Free_form_surfaceContext::outer_trimming_loop() {
  return getRuleContexts<WavefrontOBJParser::Outer_trimming_loopContext>();
}

WavefrontOBJParser::Outer_trimming_loopContext* WavefrontOBJParser::Free_form_surfaceContext::outer_trimming_loop(size_t i) {
  return getRuleContext<WavefrontOBJParser::Outer_trimming_loopContext>(i);
}

std::vector<WavefrontOBJParser::Inner_trimming_loopContext *> WavefrontOBJParser::Free_form_surfaceContext::inner_trimming_loop() {
  return getRuleContexts<WavefrontOBJParser::Inner_trimming_loopContext>();
}

WavefrontOBJParser::Inner_trimming_loopContext* WavefrontOBJParser::Free_form_surfaceContext::inner_trimming_loop(size_t i) {
  return getRuleContext<WavefrontOBJParser::Inner_trimming_loopContext>(i);
}

std::vector<WavefrontOBJParser::Special_curveContext *> WavefrontOBJParser::Free_form_surfaceContext::special_curve() {
  return getRuleContexts<WavefrontOBJParser::Special_curveContext>();
}

WavefrontOBJParser::Special_curveContext* WavefrontOBJParser::Free_form_surfaceContext::special_curve(size_t i) {
  return getRuleContext<WavefrontOBJParser::Special_curveContext>(i);
}

std::vector<WavefrontOBJParser::Special_pointContext *> WavefrontOBJParser::Free_form_surfaceContext::special_point() {
  return getRuleContexts<WavefrontOBJParser::Special_pointContext>();
}

WavefrontOBJParser::Special_pointContext* WavefrontOBJParser::Free_form_surfaceContext::special_point(size_t i) {
  return getRuleContext<WavefrontOBJParser::Special_pointContext>(i);
}


size_t WavefrontOBJParser::Free_form_surfaceContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleFree_form_surface;
}

void WavefrontOBJParser::Free_form_surfaceContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFree_form_surface(this);
}

void WavefrontOBJParser::Free_form_surfaceContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFree_form_surface(this);
}

WavefrontOBJParser::Free_form_surfaceContext* WavefrontOBJParser::free_form_surface() {
  Free_form_surfaceContext *_localctx = _tracker.createInstance<Free_form_surfaceContext>(_ctx, getState());
  enterRule(_localctx, 30, WavefrontOBJParser::RuleFree_form_surface);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(227);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case WavefrontOBJParser::T__19: {
        setState(224);
        curve();
        break;
      }

      case WavefrontOBJParser::T__20: {
        setState(225);
        curve2d();
        break;
      }

      case WavefrontOBJParser::T__21: {
        setState(226);
        surface();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    setState(230); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(229);
      match(WavefrontOBJParser::NL);
      setState(232); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::NL);
    setState(248);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << WavefrontOBJParser::T__22)
      | (1ULL << WavefrontOBJParser::T__23)
      | (1ULL << WavefrontOBJParser::T__24)
      | (1ULL << WavefrontOBJParser::T__25)
      | (1ULL << WavefrontOBJParser::T__26))) != 0)) {
      setState(239);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case WavefrontOBJParser::T__22: {
          setState(234);
          parameter();
          break;
        }

        case WavefrontOBJParser::T__23: {
          setState(235);
          outer_trimming_loop();
          break;
        }

        case WavefrontOBJParser::T__24: {
          setState(236);
          inner_trimming_loop();
          break;
        }

        case WavefrontOBJParser::T__25: {
          setState(237);
          special_curve();
          break;
        }

        case WavefrontOBJParser::T__26: {
          setState(238);
          special_point();
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      setState(242); 
      _errHandler->sync(this);
      _la = _input->LA(1);
      do {
        setState(241);
        match(WavefrontOBJParser::NL);
        setState(244); 
        _errHandler->sync(this);
        _la = _input->LA(1);
      } while (_la == WavefrontOBJParser::NL);
      setState(250);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(251);
    end();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CurveContext ------------------------------------------------------------------

WavefrontOBJParser::CurveContext::CurveContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::CurveContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::CurveContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::CurveContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::CurveContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::CurveContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleCurve;
}

void WavefrontOBJParser::CurveContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCurve(this);
}

void WavefrontOBJParser::CurveContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCurve(this);
}

WavefrontOBJParser::CurveContext* WavefrontOBJParser::curve() {
  CurveContext *_localctx = _tracker.createInstance<CurveContext>(_ctx, getState());
  enterRule(_localctx, 32, WavefrontOBJParser::RuleCurve);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(253);
    match(WavefrontOBJParser::T__19);
    setState(254);
    dynamic_cast<CurveContext *>(_localctx)->u0 = decimal();
    setState(255);
    dynamic_cast<CurveContext *>(_localctx)->u1 = decimal();
    setState(257); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(256);
      dynamic_cast<CurveContext *>(_localctx)->v = match(WavefrontOBJParser::INTEGER);
      setState(259); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Curve2dContext ------------------------------------------------------------------

WavefrontOBJParser::Curve2dContext::Curve2dContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Curve2dContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::Curve2dContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::Curve2dContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleCurve2d;
}

void WavefrontOBJParser::Curve2dContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCurve2d(this);
}

void WavefrontOBJParser::Curve2dContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCurve2d(this);
}

WavefrontOBJParser::Curve2dContext* WavefrontOBJParser::curve2d() {
  Curve2dContext *_localctx = _tracker.createInstance<Curve2dContext>(_ctx, getState());
  enterRule(_localctx, 34, WavefrontOBJParser::RuleCurve2d);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(261);
    match(WavefrontOBJParser::T__20);
    setState(262);
    dynamic_cast<Curve2dContext *>(_localctx)->vp1 = match(WavefrontOBJParser::INTEGER);
    setState(264); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(263);
      dynamic_cast<Curve2dContext *>(_localctx)->vp2 = match(WavefrontOBJParser::INTEGER);
      setState(266); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SurfaceContext ------------------------------------------------------------------

WavefrontOBJParser::SurfaceContext::SurfaceContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::SurfaceContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::SurfaceContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::SurfaceContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::SurfaceContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::SurfaceContext::INTEGER_PAIR() {
  return getTokens(WavefrontOBJParser::INTEGER_PAIR);
}

tree::TerminalNode* WavefrontOBJParser::SurfaceContext::INTEGER_PAIR(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER_PAIR, i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::SurfaceContext::INTEGER_TRIPLET() {
  return getTokens(WavefrontOBJParser::INTEGER_TRIPLET);
}

tree::TerminalNode* WavefrontOBJParser::SurfaceContext::INTEGER_TRIPLET(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER_TRIPLET, i);
}


size_t WavefrontOBJParser::SurfaceContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleSurface;
}

void WavefrontOBJParser::SurfaceContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSurface(this);
}

void WavefrontOBJParser::SurfaceContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSurface(this);
}

WavefrontOBJParser::SurfaceContext* WavefrontOBJParser::surface() {
  SurfaceContext *_localctx = _tracker.createInstance<SurfaceContext>(_ctx, getState());
  enterRule(_localctx, 36, WavefrontOBJParser::RuleSurface);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(268);
    match(WavefrontOBJParser::T__21);
    setState(269);
    dynamic_cast<SurfaceContext *>(_localctx)->s0 = decimal();
    setState(270);
    dynamic_cast<SurfaceContext *>(_localctx)->s1 = decimal();
    setState(271);
    dynamic_cast<SurfaceContext *>(_localctx)->t0 = decimal();
    setState(272);
    dynamic_cast<SurfaceContext *>(_localctx)->t1 = decimal();
    setState(274); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(273);
      dynamic_cast<SurfaceContext *>(_localctx)->v = _input->LT(1);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << WavefrontOBJParser::INTEGER_PAIR)
        | (1ULL << WavefrontOBJParser::INTEGER_TRIPLET)
        | (1ULL << WavefrontOBJParser::INTEGER))) != 0))) {
        dynamic_cast<SurfaceContext *>(_localctx)->v = _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(276); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << WavefrontOBJParser::INTEGER_PAIR)
      | (1ULL << WavefrontOBJParser::INTEGER_TRIPLET)
      | (1ULL << WavefrontOBJParser::INTEGER))) != 0));
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParameterContext ------------------------------------------------------------------

WavefrontOBJParser::ParameterContext::ParameterContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::ParameterContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::ParameterContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::ParameterContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleParameter;
}

void WavefrontOBJParser::ParameterContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParameter(this);
}

void WavefrontOBJParser::ParameterContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParameter(this);
}

WavefrontOBJParser::ParameterContext* WavefrontOBJParser::parameter() {
  ParameterContext *_localctx = _tracker.createInstance<ParameterContext>(_ctx, getState());
  enterRule(_localctx, 38, WavefrontOBJParser::RuleParameter);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(278);
    match(WavefrontOBJParser::T__22);
    setState(279);
    _la = _input->LA(1);
    if (!(_la == WavefrontOBJParser::T__1

    || _la == WavefrontOBJParser::T__14)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(281); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(280);
      dynamic_cast<ParameterContext *>(_localctx)->p = decimal();
      setState(283); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Outer_trimming_loopContext ------------------------------------------------------------------

WavefrontOBJParser::Outer_trimming_loopContext::Outer_trimming_loopContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Outer_trimming_loopContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Outer_trimming_loopContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Outer_trimming_loopContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::Outer_trimming_loopContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::Outer_trimming_loopContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleOuter_trimming_loop;
}

void WavefrontOBJParser::Outer_trimming_loopContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterOuter_trimming_loop(this);
}

void WavefrontOBJParser::Outer_trimming_loopContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitOuter_trimming_loop(this);
}

WavefrontOBJParser::Outer_trimming_loopContext* WavefrontOBJParser::outer_trimming_loop() {
  Outer_trimming_loopContext *_localctx = _tracker.createInstance<Outer_trimming_loopContext>(_ctx, getState());
  enterRule(_localctx, 40, WavefrontOBJParser::RuleOuter_trimming_loop);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(285);
    match(WavefrontOBJParser::T__23);
    setState(290); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(286);
      dynamic_cast<Outer_trimming_loopContext *>(_localctx)->u0 = decimal();
      setState(287);
      dynamic_cast<Outer_trimming_loopContext *>(_localctx)->u1 = decimal();
      setState(288);
      dynamic_cast<Outer_trimming_loopContext *>(_localctx)->curv2d = match(WavefrontOBJParser::INTEGER);
      setState(292); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Inner_trimming_loopContext ------------------------------------------------------------------

WavefrontOBJParser::Inner_trimming_loopContext::Inner_trimming_loopContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Inner_trimming_loopContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Inner_trimming_loopContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Inner_trimming_loopContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::Inner_trimming_loopContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::Inner_trimming_loopContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleInner_trimming_loop;
}

void WavefrontOBJParser::Inner_trimming_loopContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterInner_trimming_loop(this);
}

void WavefrontOBJParser::Inner_trimming_loopContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitInner_trimming_loop(this);
}

WavefrontOBJParser::Inner_trimming_loopContext* WavefrontOBJParser::inner_trimming_loop() {
  Inner_trimming_loopContext *_localctx = _tracker.createInstance<Inner_trimming_loopContext>(_ctx, getState());
  enterRule(_localctx, 42, WavefrontOBJParser::RuleInner_trimming_loop);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(294);
    match(WavefrontOBJParser::T__24);
    setState(299); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(295);
      dynamic_cast<Inner_trimming_loopContext *>(_localctx)->u0 = decimal();
      setState(296);
      dynamic_cast<Inner_trimming_loopContext *>(_localctx)->u1 = decimal();
      setState(297);
      dynamic_cast<Inner_trimming_loopContext *>(_localctx)->curv2d = match(WavefrontOBJParser::INTEGER);
      setState(301); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Special_curveContext ------------------------------------------------------------------

WavefrontOBJParser::Special_curveContext::Special_curveContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Special_curveContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Special_curveContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Special_curveContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::Special_curveContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::Special_curveContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleSpecial_curve;
}

void WavefrontOBJParser::Special_curveContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSpecial_curve(this);
}

void WavefrontOBJParser::Special_curveContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSpecial_curve(this);
}

WavefrontOBJParser::Special_curveContext* WavefrontOBJParser::special_curve() {
  Special_curveContext *_localctx = _tracker.createInstance<Special_curveContext>(_ctx, getState());
  enterRule(_localctx, 44, WavefrontOBJParser::RuleSpecial_curve);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(303);
    match(WavefrontOBJParser::T__25);
    setState(308); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(304);
      dynamic_cast<Special_curveContext *>(_localctx)->u0 = decimal();
      setState(305);
      dynamic_cast<Special_curveContext *>(_localctx)->u1 = decimal();
      setState(306);
      dynamic_cast<Special_curveContext *>(_localctx)->curv2d = match(WavefrontOBJParser::INTEGER);
      setState(310); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Special_pointContext ------------------------------------------------------------------

WavefrontOBJParser::Special_pointContext::Special_pointContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Special_pointContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::Special_pointContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}


size_t WavefrontOBJParser::Special_pointContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleSpecial_point;
}

void WavefrontOBJParser::Special_pointContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSpecial_point(this);
}

void WavefrontOBJParser::Special_pointContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSpecial_point(this);
}

WavefrontOBJParser::Special_pointContext* WavefrontOBJParser::special_point() {
  Special_pointContext *_localctx = _tracker.createInstance<Special_pointContext>(_ctx, getState());
  enterRule(_localctx, 46, WavefrontOBJParser::RuleSpecial_point);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(312);
    match(WavefrontOBJParser::T__26);
    setState(314); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(313);
      dynamic_cast<Special_pointContext *>(_localctx)->vp = match(WavefrontOBJParser::INTEGER);
      setState(316); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::INTEGER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- EndContext ------------------------------------------------------------------

WavefrontOBJParser::EndContext::EndContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t WavefrontOBJParser::EndContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleEnd;
}

void WavefrontOBJParser::EndContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterEnd(this);
}

void WavefrontOBJParser::EndContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitEnd(this);
}

WavefrontOBJParser::EndContext* WavefrontOBJParser::end() {
  EndContext *_localctx = _tracker.createInstance<EndContext>(_ctx, getState());
  enterRule(_localctx, 48, WavefrontOBJParser::RuleEnd);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(318);
    match(WavefrontOBJParser::T__27);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ConnectivityContext ------------------------------------------------------------------

WavefrontOBJParser::ConnectivityContext::ConnectivityContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::ConnectivityContext::INTEGER() {
  return getTokens(WavefrontOBJParser::INTEGER);
}

tree::TerminalNode* WavefrontOBJParser::ConnectivityContext::INTEGER(size_t i) {
  return getToken(WavefrontOBJParser::INTEGER, i);
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::ConnectivityContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::ConnectivityContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::ConnectivityContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleConnectivity;
}

void WavefrontOBJParser::ConnectivityContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterConnectivity(this);
}

void WavefrontOBJParser::ConnectivityContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitConnectivity(this);
}

WavefrontOBJParser::ConnectivityContext* WavefrontOBJParser::connectivity() {
  ConnectivityContext *_localctx = _tracker.createInstance<ConnectivityContext>(_ctx, getState());
  enterRule(_localctx, 50, WavefrontOBJParser::RuleConnectivity);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(320);
    match(WavefrontOBJParser::T__28);
    setState(321);
    dynamic_cast<ConnectivityContext *>(_localctx)->surf_1 = match(WavefrontOBJParser::INTEGER);
    setState(322);
    dynamic_cast<ConnectivityContext *>(_localctx)->q0_1 = decimal();
    setState(323);
    dynamic_cast<ConnectivityContext *>(_localctx)->q1_1 = decimal();
    setState(324);
    dynamic_cast<ConnectivityContext *>(_localctx)->curv2d_1 = match(WavefrontOBJParser::INTEGER);
    setState(325);
    dynamic_cast<ConnectivityContext *>(_localctx)->surf_2 = match(WavefrontOBJParser::INTEGER);
    setState(326);
    dynamic_cast<ConnectivityContext *>(_localctx)->q0_2 = decimal();
    setState(327);
    dynamic_cast<ConnectivityContext *>(_localctx)->q1_2 = decimal();
    setState(328);
    dynamic_cast<ConnectivityContext *>(_localctx)->curv2d_2 = match(WavefrontOBJParser::INTEGER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- GroupContext ------------------------------------------------------------------

WavefrontOBJParser::GroupContext::GroupContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::GroupContext::NAME() {
  return getTokens(WavefrontOBJParser::NAME);
}

tree::TerminalNode* WavefrontOBJParser::GroupContext::NAME(size_t i) {
  return getToken(WavefrontOBJParser::NAME, i);
}


size_t WavefrontOBJParser::GroupContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleGroup;
}

void WavefrontOBJParser::GroupContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterGroup(this);
}

void WavefrontOBJParser::GroupContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitGroup(this);
}

WavefrontOBJParser::GroupContext* WavefrontOBJParser::group() {
  GroupContext *_localctx = _tracker.createInstance<GroupContext>(_ctx, getState());
  enterRule(_localctx, 52, WavefrontOBJParser::RuleGroup);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(330);
    match(WavefrontOBJParser::T__29);
    setState(332); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(331);
      dynamic_cast<GroupContext *>(_localctx)->group_name = match(WavefrontOBJParser::NAME);
      setState(334); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::NAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Smoothing_groupContext ------------------------------------------------------------------

WavefrontOBJParser::Smoothing_groupContext::Smoothing_groupContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Smoothing_groupContext::INTEGER() {
  return getToken(WavefrontOBJParser::INTEGER, 0);
}


size_t WavefrontOBJParser::Smoothing_groupContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleSmoothing_group;
}

void WavefrontOBJParser::Smoothing_groupContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSmoothing_group(this);
}

void WavefrontOBJParser::Smoothing_groupContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSmoothing_group(this);
}

WavefrontOBJParser::Smoothing_groupContext* WavefrontOBJParser::smoothing_group() {
  Smoothing_groupContext *_localctx = _tracker.createInstance<Smoothing_groupContext>(_ctx, getState());
  enterRule(_localctx, 54, WavefrontOBJParser::RuleSmoothing_group);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(336);
    match(WavefrontOBJParser::T__30);
    setState(339);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case WavefrontOBJParser::INTEGER: {
        setState(337);
        dynamic_cast<Smoothing_groupContext *>(_localctx)->group_number = match(WavefrontOBJParser::INTEGER);
        break;
      }

      case WavefrontOBJParser::T__31: {
        setState(338);
        match(WavefrontOBJParser::T__31);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Merging_groupContext ------------------------------------------------------------------

WavefrontOBJParser::Merging_groupContext::Merging_groupContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Merging_groupContext::INTEGER() {
  return getToken(WavefrontOBJParser::INTEGER, 0);
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Merging_groupContext::decimal() {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(0);
}


size_t WavefrontOBJParser::Merging_groupContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleMerging_group;
}

void WavefrontOBJParser::Merging_groupContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMerging_group(this);
}

void WavefrontOBJParser::Merging_groupContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMerging_group(this);
}

WavefrontOBJParser::Merging_groupContext* WavefrontOBJParser::merging_group() {
  Merging_groupContext *_localctx = _tracker.createInstance<Merging_groupContext>(_ctx, getState());
  enterRule(_localctx, 56, WavefrontOBJParser::RuleMerging_group);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(341);
    match(WavefrontOBJParser::T__32);
    setState(345);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case WavefrontOBJParser::INTEGER: {
        setState(342);
        dynamic_cast<Merging_groupContext *>(_localctx)->group_number = match(WavefrontOBJParser::INTEGER);
        setState(343);
        dynamic_cast<Merging_groupContext *>(_localctx)->res = decimal();
        break;
      }

      case WavefrontOBJParser::T__31: {
        setState(344);
        match(WavefrontOBJParser::T__31);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Object_nameContext ------------------------------------------------------------------

WavefrontOBJParser::Object_nameContext::Object_nameContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Object_nameContext::NAME() {
  return getToken(WavefrontOBJParser::NAME, 0);
}


size_t WavefrontOBJParser::Object_nameContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleObject_name;
}

void WavefrontOBJParser::Object_nameContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterObject_name(this);
}

void WavefrontOBJParser::Object_nameContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitObject_name(this);
}

WavefrontOBJParser::Object_nameContext* WavefrontOBJParser::object_name() {
  Object_nameContext *_localctx = _tracker.createInstance<Object_nameContext>(_ctx, getState());
  enterRule(_localctx, 58, WavefrontOBJParser::RuleObject_name);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(347);
    match(WavefrontOBJParser::T__33);
    setState(348);
    dynamic_cast<Object_nameContext *>(_localctx)->name = match(WavefrontOBJParser::NAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- BevelContext ------------------------------------------------------------------

WavefrontOBJParser::BevelContext::BevelContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t WavefrontOBJParser::BevelContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleBevel;
}

void WavefrontOBJParser::BevelContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBevel(this);
}

void WavefrontOBJParser::BevelContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBevel(this);
}

WavefrontOBJParser::BevelContext* WavefrontOBJParser::bevel() {
  BevelContext *_localctx = _tracker.createInstance<BevelContext>(_ctx, getState());
  enterRule(_localctx, 60, WavefrontOBJParser::RuleBevel);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(350);
    match(WavefrontOBJParser::T__34);
    setState(351);
    _la = _input->LA(1);
    if (!(_la == WavefrontOBJParser::T__31

    || _la == WavefrontOBJParser::T__35)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Color_interpolationContext ------------------------------------------------------------------

WavefrontOBJParser::Color_interpolationContext::Color_interpolationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t WavefrontOBJParser::Color_interpolationContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleColor_interpolation;
}

void WavefrontOBJParser::Color_interpolationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterColor_interpolation(this);
}

void WavefrontOBJParser::Color_interpolationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitColor_interpolation(this);
}

WavefrontOBJParser::Color_interpolationContext* WavefrontOBJParser::color_interpolation() {
  Color_interpolationContext *_localctx = _tracker.createInstance<Color_interpolationContext>(_ctx, getState());
  enterRule(_localctx, 62, WavefrontOBJParser::RuleColor_interpolation);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(353);
    match(WavefrontOBJParser::T__36);
    setState(354);
    _la = _input->LA(1);
    if (!(_la == WavefrontOBJParser::T__31

    || _la == WavefrontOBJParser::T__35)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Dissolve_interpolationContext ------------------------------------------------------------------

WavefrontOBJParser::Dissolve_interpolationContext::Dissolve_interpolationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t WavefrontOBJParser::Dissolve_interpolationContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleDissolve_interpolation;
}

void WavefrontOBJParser::Dissolve_interpolationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDissolve_interpolation(this);
}

void WavefrontOBJParser::Dissolve_interpolationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDissolve_interpolation(this);
}

WavefrontOBJParser::Dissolve_interpolationContext* WavefrontOBJParser::dissolve_interpolation() {
  Dissolve_interpolationContext *_localctx = _tracker.createInstance<Dissolve_interpolationContext>(_ctx, getState());
  enterRule(_localctx, 64, WavefrontOBJParser::RuleDissolve_interpolation);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(356);
    match(WavefrontOBJParser::T__37);
    setState(357);
    _la = _input->LA(1);
    if (!(_la == WavefrontOBJParser::T__31

    || _la == WavefrontOBJParser::T__35)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Level_of_detailContext ------------------------------------------------------------------

WavefrontOBJParser::Level_of_detailContext::Level_of_detailContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Level_of_detailContext::INTEGER() {
  return getToken(WavefrontOBJParser::INTEGER, 0);
}


size_t WavefrontOBJParser::Level_of_detailContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleLevel_of_detail;
}

void WavefrontOBJParser::Level_of_detailContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLevel_of_detail(this);
}

void WavefrontOBJParser::Level_of_detailContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLevel_of_detail(this);
}

WavefrontOBJParser::Level_of_detailContext* WavefrontOBJParser::level_of_detail() {
  Level_of_detailContext *_localctx = _tracker.createInstance<Level_of_detailContext>(_ctx, getState());
  enterRule(_localctx, 66, WavefrontOBJParser::RuleLevel_of_detail);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(359);
    match(WavefrontOBJParser::T__38);
    setState(360);
    dynamic_cast<Level_of_detailContext *>(_localctx)->level = match(WavefrontOBJParser::INTEGER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Map_libraryContext ------------------------------------------------------------------

WavefrontOBJParser::Map_libraryContext::Map_libraryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> WavefrontOBJParser::Map_libraryContext::FILENAME() {
  return getTokens(WavefrontOBJParser::FILENAME);
}

tree::TerminalNode* WavefrontOBJParser::Map_libraryContext::FILENAME(size_t i) {
  return getToken(WavefrontOBJParser::FILENAME, i);
}


size_t WavefrontOBJParser::Map_libraryContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleMap_library;
}

void WavefrontOBJParser::Map_libraryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMap_library(this);
}

void WavefrontOBJParser::Map_libraryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMap_library(this);
}

WavefrontOBJParser::Map_libraryContext* WavefrontOBJParser::map_library() {
  Map_libraryContext *_localctx = _tracker.createInstance<Map_libraryContext>(_ctx, getState());
  enterRule(_localctx, 68, WavefrontOBJParser::RuleMap_library);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(362);
    match(WavefrontOBJParser::T__39);
    setState(364); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(363);
      dynamic_cast<Map_libraryContext *>(_localctx)->filename = match(WavefrontOBJParser::FILENAME);
      setState(366); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == WavefrontOBJParser::FILENAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Use_mapContext ------------------------------------------------------------------

WavefrontOBJParser::Use_mapContext::Use_mapContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Use_mapContext::NAME() {
  return getToken(WavefrontOBJParser::NAME, 0);
}


size_t WavefrontOBJParser::Use_mapContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleUse_map;
}

void WavefrontOBJParser::Use_mapContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterUse_map(this);
}

void WavefrontOBJParser::Use_mapContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitUse_map(this);
}

WavefrontOBJParser::Use_mapContext* WavefrontOBJParser::use_map() {
  Use_mapContext *_localctx = _tracker.createInstance<Use_mapContext>(_ctx, getState());
  enterRule(_localctx, 70, WavefrontOBJParser::RuleUse_map);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(368);
    match(WavefrontOBJParser::T__40);
    setState(371);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case WavefrontOBJParser::NAME: {
        setState(369);
        dynamic_cast<Use_mapContext *>(_localctx)->map_name = match(WavefrontOBJParser::NAME);
        break;
      }

      case WavefrontOBJParser::T__31: {
        setState(370);
        match(WavefrontOBJParser::T__31);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Material_libraryContext ------------------------------------------------------------------

WavefrontOBJParser::Material_libraryContext::Material_libraryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Material_libraryContext::FILENAME() {
  return getToken(WavefrontOBJParser::FILENAME, 0);
}


size_t WavefrontOBJParser::Material_libraryContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleMaterial_library;
}

void WavefrontOBJParser::Material_libraryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMaterial_library(this);
}

void WavefrontOBJParser::Material_libraryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMaterial_library(this);
}

WavefrontOBJParser::Material_libraryContext* WavefrontOBJParser::material_library() {
  Material_libraryContext *_localctx = _tracker.createInstance<Material_libraryContext>(_ctx, getState());
  enterRule(_localctx, 72, WavefrontOBJParser::RuleMaterial_library);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(373);
    match(WavefrontOBJParser::T__41);
    setState(374);
    dynamic_cast<Material_libraryContext *>(_localctx)->filename = match(WavefrontOBJParser::FILENAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Use_materialContext ------------------------------------------------------------------

WavefrontOBJParser::Use_materialContext::Use_materialContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Use_materialContext::NAME() {
  return getToken(WavefrontOBJParser::NAME, 0);
}


size_t WavefrontOBJParser::Use_materialContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleUse_material;
}

void WavefrontOBJParser::Use_materialContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterUse_material(this);
}

void WavefrontOBJParser::Use_materialContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitUse_material(this);
}

WavefrontOBJParser::Use_materialContext* WavefrontOBJParser::use_material() {
  Use_materialContext *_localctx = _tracker.createInstance<Use_materialContext>(_ctx, getState());
  enterRule(_localctx, 74, WavefrontOBJParser::RuleUse_material);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(376);
    match(WavefrontOBJParser::T__42);
    setState(377);
    match(WavefrontOBJParser::NAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Shadow_objectContext ------------------------------------------------------------------

WavefrontOBJParser::Shadow_objectContext::Shadow_objectContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Shadow_objectContext::FILENAME() {
  return getToken(WavefrontOBJParser::FILENAME, 0);
}


size_t WavefrontOBJParser::Shadow_objectContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleShadow_object;
}

void WavefrontOBJParser::Shadow_objectContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterShadow_object(this);
}

void WavefrontOBJParser::Shadow_objectContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitShadow_object(this);
}

WavefrontOBJParser::Shadow_objectContext* WavefrontOBJParser::shadow_object() {
  Shadow_objectContext *_localctx = _tracker.createInstance<Shadow_objectContext>(_ctx, getState());
  enterRule(_localctx, 76, WavefrontOBJParser::RuleShadow_object);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(379);
    match(WavefrontOBJParser::T__43);
    setState(380);
    dynamic_cast<Shadow_objectContext *>(_localctx)->filename = match(WavefrontOBJParser::FILENAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Trace_objectContext ------------------------------------------------------------------

WavefrontOBJParser::Trace_objectContext::Trace_objectContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::Trace_objectContext::FILENAME() {
  return getToken(WavefrontOBJParser::FILENAME, 0);
}


size_t WavefrontOBJParser::Trace_objectContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleTrace_object;
}

void WavefrontOBJParser::Trace_objectContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTrace_object(this);
}

void WavefrontOBJParser::Trace_objectContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTrace_object(this);
}

WavefrontOBJParser::Trace_objectContext* WavefrontOBJParser::trace_object() {
  Trace_objectContext *_localctx = _tracker.createInstance<Trace_objectContext>(_ctx, getState());
  enterRule(_localctx, 78, WavefrontOBJParser::RuleTrace_object);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(382);
    match(WavefrontOBJParser::T__44);
    setState(383);
    dynamic_cast<Trace_objectContext *>(_localctx)->filename = match(WavefrontOBJParser::FILENAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Curve_approximation_techniqueContext ------------------------------------------------------------------

WavefrontOBJParser::Curve_approximation_techniqueContext::Curve_approximation_techniqueContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Curve_approximation_techniqueContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Curve_approximation_techniqueContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::Curve_approximation_techniqueContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleCurve_approximation_technique;
}

void WavefrontOBJParser::Curve_approximation_techniqueContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCurve_approximation_technique(this);
}

void WavefrontOBJParser::Curve_approximation_techniqueContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCurve_approximation_technique(this);
}

WavefrontOBJParser::Curve_approximation_techniqueContext* WavefrontOBJParser::curve_approximation_technique() {
  Curve_approximation_techniqueContext *_localctx = _tracker.createInstance<Curve_approximation_techniqueContext>(_ctx, getState());
  enterRule(_localctx, 80, WavefrontOBJParser::RuleCurve_approximation_technique);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(385);
    match(WavefrontOBJParser::T__45);
    setState(394);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case WavefrontOBJParser::T__46: {
        setState(386);
        match(WavefrontOBJParser::T__46);
        setState(387);
        dynamic_cast<Curve_approximation_techniqueContext *>(_localctx)->res = decimal();
        break;
      }

      case WavefrontOBJParser::T__47: {
        setState(388);
        match(WavefrontOBJParser::T__47);
        setState(389);
        dynamic_cast<Curve_approximation_techniqueContext *>(_localctx)->maxlength = decimal();
        break;
      }

      case WavefrontOBJParser::T__19: {
        setState(390);
        match(WavefrontOBJParser::T__19);
        setState(391);
        dynamic_cast<Curve_approximation_techniqueContext *>(_localctx)->maxdist = decimal();
        setState(392);
        dynamic_cast<Curve_approximation_techniqueContext *>(_localctx)->maxangle = decimal();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Surface_approximation_techniqueContext ------------------------------------------------------------------

WavefrontOBJParser::Surface_approximation_techniqueContext::Surface_approximation_techniqueContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<WavefrontOBJParser::DecimalContext *> WavefrontOBJParser::Surface_approximation_techniqueContext::decimal() {
  return getRuleContexts<WavefrontOBJParser::DecimalContext>();
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::Surface_approximation_techniqueContext::decimal(size_t i) {
  return getRuleContext<WavefrontOBJParser::DecimalContext>(i);
}


size_t WavefrontOBJParser::Surface_approximation_techniqueContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleSurface_approximation_technique;
}

void WavefrontOBJParser::Surface_approximation_techniqueContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSurface_approximation_technique(this);
}

void WavefrontOBJParser::Surface_approximation_techniqueContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSurface_approximation_technique(this);
}

WavefrontOBJParser::Surface_approximation_techniqueContext* WavefrontOBJParser::surface_approximation_technique() {
  Surface_approximation_techniqueContext *_localctx = _tracker.createInstance<Surface_approximation_techniqueContext>(_ctx, getState());
  enterRule(_localctx, 82, WavefrontOBJParser::RuleSurface_approximation_technique);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(396);
    match(WavefrontOBJParser::T__48);
    setState(409);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case WavefrontOBJParser::T__49: {
        setState(397);
        match(WavefrontOBJParser::T__49);
        setState(398);
        dynamic_cast<Surface_approximation_techniqueContext *>(_localctx)->ures = decimal();
        setState(399);
        dynamic_cast<Surface_approximation_techniqueContext *>(_localctx)->vres = decimal();
        break;
      }

      case WavefrontOBJParser::T__50: {
        setState(401);
        match(WavefrontOBJParser::T__50);
        setState(402);
        dynamic_cast<Surface_approximation_techniqueContext *>(_localctx)->uvres = decimal();
        break;
      }

      case WavefrontOBJParser::T__47: {
        setState(403);
        match(WavefrontOBJParser::T__47);
        setState(404);
        dynamic_cast<Surface_approximation_techniqueContext *>(_localctx)->maxlength = decimal();
        break;
      }

      case WavefrontOBJParser::T__19: {
        setState(405);
        match(WavefrontOBJParser::T__19);
        setState(406);
        dynamic_cast<Surface_approximation_techniqueContext *>(_localctx)->maxdist = decimal();
        setState(407);
        dynamic_cast<Surface_approximation_techniqueContext *>(_localctx)->maxangle = decimal();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DecimalContext ------------------------------------------------------------------

WavefrontOBJParser::DecimalContext::DecimalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* WavefrontOBJParser::DecimalContext::DECIMAL() {
  return getToken(WavefrontOBJParser::DECIMAL, 0);
}

tree::TerminalNode* WavefrontOBJParser::DecimalContext::INTEGER() {
  return getToken(WavefrontOBJParser::INTEGER, 0);
}


size_t WavefrontOBJParser::DecimalContext::getRuleIndex() const {
  return WavefrontOBJParser::RuleDecimal;
}

void WavefrontOBJParser::DecimalContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDecimal(this);
}

void WavefrontOBJParser::DecimalContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<WavefrontOBJListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDecimal(this);
}

WavefrontOBJParser::DecimalContext* WavefrontOBJParser::decimal() {
  DecimalContext *_localctx = _tracker.createInstance<DecimalContext>(_ctx, getState());
  enterRule(_localctx, 84, WavefrontOBJParser::RuleDecimal);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(411);
    _la = _input->LA(1);
    if (!(_la == WavefrontOBJParser::INTEGER

    || _la == WavefrontOBJParser::DECIMAL)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

// Static vars and initialization.
std::vector<dfa::DFA> WavefrontOBJParser::_decisionToDFA;
atn::PredictionContextCache WavefrontOBJParser::_sharedContextCache;

// We own the ATN which in turn owns the ATN states.
atn::ATN WavefrontOBJParser::_atn;
std::vector<uint16_t> WavefrontOBJParser::_serializedATN;

std::vector<std::string> WavefrontOBJParser::_ruleNames = {
  "start_", "statement", "call", "csh", "vertex", "vertex_parameter", "vertex_normal", 
  "vertex_texture", "curve_surface_type", "degree", "basis_matrix", "step", 
  "points", "lines", "faces", "free_form_surface", "curve", "curve2d", "surface", 
  "parameter", "outer_trimming_loop", "inner_trimming_loop", "special_curve", 
  "special_point", "end", "connectivity", "group", "smoothing_group", "merging_group", 
  "object_name", "bevel", "color_interpolation", "dissolve_interpolation", 
  "level_of_detail", "map_library", "use_map", "material_library", "use_material", 
  "shadow_object", "trace_object", "curve_approximation_technique", "surface_approximation_technique", 
  "decimal"
};

std::vector<std::string> WavefrontOBJParser::_literalNames = {
  "", "'-'", "'v'", "'vp'", "'vn'", "'vt'", "'cstype'", "'rat'", "'bmatrix'", 
  "'bezier'", "'bspline'", "'cardinal'", "'taylor'", "'deg'", "'bmat'", 
  "'u'", "'step'", "'p'", "'l'", "'f'", "'curv'", "'curv2'", "'surf'", "'parm'", 
  "'trim'", "'hole'", "'scrv'", "'sp'", "'end'", "'con'", "'g'", "'s'", 
  "'off'", "'mg'", "'o'", "'bevel'", "'on'", "'c_interp'", "'d_interp'", 
  "'lod'", "'maplib'", "'usemap'", "'mtllib'", "'usemtl'", "'shadow_obj'", 
  "'trace_obj'", "'ctech'", "'cparm'", "'cspace'", "'stech'", "'cparma'", 
  "'cparmb'"
};

std::vector<std::string> WavefrontOBJParser::_symbolicNames = {
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "INTEGER_PAIR", 
  "INTEGER_TRIPLET", "INTEGER", "DECIMAL", "COMMENT", "NAME", "FILENAME", 
  "WS", "NL", "NON_NL", "NON_WS"
};

dfa::Vocabulary WavefrontOBJParser::_vocabulary(_literalNames, _symbolicNames);

std::vector<std::string> WavefrontOBJParser::_tokenNames;

WavefrontOBJParser::Initializer::Initializer() {
	for (size_t i = 0; i < _symbolicNames.size(); ++i) {
		std::string name = _vocabulary.getLiteralName(i);
		if (name.empty()) {
			name = _vocabulary.getSymbolicName(i);
		}

		if (name.empty()) {
			_tokenNames.push_back("<INVALID>");
		} else {
      _tokenNames.push_back(name);
    }
	}

  _serializedATN = {
    0x3, 0x608b, 0xa72a, 0x8133, 0xb9ed, 0x417c, 0x3be7, 0x7786, 0x5964, 
    0x3, 0x40, 0x1a0, 0x4, 0x2, 0x9, 0x2, 0x4, 0x3, 0x9, 0x3, 0x4, 0x4, 
    0x9, 0x4, 0x4, 0x5, 0x9, 0x5, 0x4, 0x6, 0x9, 0x6, 0x4, 0x7, 0x9, 0x7, 
    0x4, 0x8, 0x9, 0x8, 0x4, 0x9, 0x9, 0x9, 0x4, 0xa, 0x9, 0xa, 0x4, 0xb, 
    0x9, 0xb, 0x4, 0xc, 0x9, 0xc, 0x4, 0xd, 0x9, 0xd, 0x4, 0xe, 0x9, 0xe, 
    0x4, 0xf, 0x9, 0xf, 0x4, 0x10, 0x9, 0x10, 0x4, 0x11, 0x9, 0x11, 0x4, 
    0x12, 0x9, 0x12, 0x4, 0x13, 0x9, 0x13, 0x4, 0x14, 0x9, 0x14, 0x4, 0x15, 
    0x9, 0x15, 0x4, 0x16, 0x9, 0x16, 0x4, 0x17, 0x9, 0x17, 0x4, 0x18, 0x9, 
    0x18, 0x4, 0x19, 0x9, 0x19, 0x4, 0x1a, 0x9, 0x1a, 0x4, 0x1b, 0x9, 0x1b, 
    0x4, 0x1c, 0x9, 0x1c, 0x4, 0x1d, 0x9, 0x1d, 0x4, 0x1e, 0x9, 0x1e, 0x4, 
    0x1f, 0x9, 0x1f, 0x4, 0x20, 0x9, 0x20, 0x4, 0x21, 0x9, 0x21, 0x4, 0x22, 
    0x9, 0x22, 0x4, 0x23, 0x9, 0x23, 0x4, 0x24, 0x9, 0x24, 0x4, 0x25, 0x9, 
    0x25, 0x4, 0x26, 0x9, 0x26, 0x4, 0x27, 0x9, 0x27, 0x4, 0x28, 0x9, 0x28, 
    0x4, 0x29, 0x9, 0x29, 0x4, 0x2a, 0x9, 0x2a, 0x4, 0x2b, 0x9, 0x2b, 0x4, 
    0x2c, 0x9, 0x2c, 0x3, 0x2, 0x7, 0x2, 0x5a, 0xa, 0x2, 0xc, 0x2, 0xe, 
    0x2, 0x5d, 0xb, 0x2, 0x3, 0x2, 0x3, 0x2, 0x6, 0x2, 0x61, 0xa, 0x2, 0xd, 
    0x2, 0xe, 0x2, 0x62, 0x3, 0x2, 0x5, 0x2, 0x66, 0xa, 0x2, 0x6, 0x2, 0x68, 
    0xa, 0x2, 0xd, 0x2, 0xe, 0x2, 0x69, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 
    0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 
    0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 
    0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 
    0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x5, 
    0x3, 0x8b, 0xa, 0x3, 0x3, 0x4, 0x3, 0x4, 0x7, 0x4, 0x8f, 0xa, 0x4, 0xc, 
    0x4, 0xe, 0x4, 0x92, 0xb, 0x4, 0x3, 0x5, 0x3, 0x5, 0x5, 0x5, 0x96, 0xa, 
    0x5, 0x3, 0x5, 0x7, 0x5, 0x99, 0xa, 0x5, 0xc, 0x5, 0xe, 0x5, 0x9c, 0xb, 
    0x5, 0x3, 0x6, 0x3, 0x6, 0x3, 0x6, 0x3, 0x6, 0x3, 0x6, 0x5, 0x6, 0xa3, 
    0xa, 0x6, 0x3, 0x7, 0x3, 0x7, 0x3, 0x7, 0x5, 0x7, 0xa8, 0xa, 0x7, 0x3, 
    0x7, 0x5, 0x7, 0xab, 0xa, 0x7, 0x3, 0x8, 0x3, 0x8, 0x3, 0x8, 0x3, 0x8, 
    0x3, 0x8, 0x3, 0x9, 0x3, 0x9, 0x3, 0x9, 0x5, 0x9, 0xb5, 0xa, 0x9, 0x3, 
    0x9, 0x5, 0x9, 0xb8, 0xa, 0x9, 0x3, 0xa, 0x3, 0xa, 0x5, 0xa, 0xbc, 0xa, 
    0xa, 0x3, 0xa, 0x3, 0xa, 0x3, 0xb, 0x3, 0xb, 0x3, 0xb, 0x5, 0xb, 0xc3, 
    0xa, 0xb, 0x3, 0xc, 0x3, 0xc, 0x3, 0xc, 0x6, 0xc, 0xc8, 0xa, 0xc, 0xd, 
    0xc, 0xe, 0xc, 0xc9, 0x3, 0xd, 0x3, 0xd, 0x3, 0xd, 0x5, 0xd, 0xcf, 0xa, 
    0xd, 0x3, 0xe, 0x3, 0xe, 0x6, 0xe, 0xd3, 0xa, 0xe, 0xd, 0xe, 0xe, 0xe, 
    0xd4, 0x3, 0xf, 0x3, 0xf, 0x6, 0xf, 0xd9, 0xa, 0xf, 0xd, 0xf, 0xe, 0xf, 
    0xda, 0x3, 0x10, 0x3, 0x10, 0x6, 0x10, 0xdf, 0xa, 0x10, 0xd, 0x10, 0xe, 
    0x10, 0xe0, 0x3, 0x11, 0x3, 0x11, 0x3, 0x11, 0x5, 0x11, 0xe6, 0xa, 0x11, 
    0x3, 0x11, 0x6, 0x11, 0xe9, 0xa, 0x11, 0xd, 0x11, 0xe, 0x11, 0xea, 0x3, 
    0x11, 0x3, 0x11, 0x3, 0x11, 0x3, 0x11, 0x3, 0x11, 0x5, 0x11, 0xf2, 0xa, 
    0x11, 0x3, 0x11, 0x6, 0x11, 0xf5, 0xa, 0x11, 0xd, 0x11, 0xe, 0x11, 0xf6, 
    0x7, 0x11, 0xf9, 0xa, 0x11, 0xc, 0x11, 0xe, 0x11, 0xfc, 0xb, 0x11, 0x3, 
    0x11, 0x3, 0x11, 0x3, 0x12, 0x3, 0x12, 0x3, 0x12, 0x3, 0x12, 0x6, 0x12, 
    0x104, 0xa, 0x12, 0xd, 0x12, 0xe, 0x12, 0x105, 0x3, 0x13, 0x3, 0x13, 
    0x3, 0x13, 0x6, 0x13, 0x10b, 0xa, 0x13, 0xd, 0x13, 0xe, 0x13, 0x10c, 
    0x3, 0x14, 0x3, 0x14, 0x3, 0x14, 0x3, 0x14, 0x3, 0x14, 0x3, 0x14, 0x6, 
    0x14, 0x115, 0xa, 0x14, 0xd, 0x14, 0xe, 0x14, 0x116, 0x3, 0x15, 0x3, 
    0x15, 0x3, 0x15, 0x6, 0x15, 0x11c, 0xa, 0x15, 0xd, 0x15, 0xe, 0x15, 
    0x11d, 0x3, 0x16, 0x3, 0x16, 0x3, 0x16, 0x3, 0x16, 0x3, 0x16, 0x6, 0x16, 
    0x125, 0xa, 0x16, 0xd, 0x16, 0xe, 0x16, 0x126, 0x3, 0x17, 0x3, 0x17, 
    0x3, 0x17, 0x3, 0x17, 0x3, 0x17, 0x6, 0x17, 0x12e, 0xa, 0x17, 0xd, 0x17, 
    0xe, 0x17, 0x12f, 0x3, 0x18, 0x3, 0x18, 0x3, 0x18, 0x3, 0x18, 0x3, 0x18, 
    0x6, 0x18, 0x137, 0xa, 0x18, 0xd, 0x18, 0xe, 0x18, 0x138, 0x3, 0x19, 
    0x3, 0x19, 0x6, 0x19, 0x13d, 0xa, 0x19, 0xd, 0x19, 0xe, 0x19, 0x13e, 
    0x3, 0x1a, 0x3, 0x1a, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 
    0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1c, 
    0x3, 0x1c, 0x6, 0x1c, 0x14f, 0xa, 0x1c, 0xd, 0x1c, 0xe, 0x1c, 0x150, 
    0x3, 0x1d, 0x3, 0x1d, 0x3, 0x1d, 0x5, 0x1d, 0x156, 0xa, 0x1d, 0x3, 0x1e, 
    0x3, 0x1e, 0x3, 0x1e, 0x3, 0x1e, 0x5, 0x1e, 0x15c, 0xa, 0x1e, 0x3, 0x1f, 
    0x3, 0x1f, 0x3, 0x1f, 0x3, 0x20, 0x3, 0x20, 0x3, 0x20, 0x3, 0x21, 0x3, 
    0x21, 0x3, 0x21, 0x3, 0x22, 0x3, 0x22, 0x3, 0x22, 0x3, 0x23, 0x3, 0x23, 
    0x3, 0x23, 0x3, 0x24, 0x3, 0x24, 0x6, 0x24, 0x16f, 0xa, 0x24, 0xd, 0x24, 
    0xe, 0x24, 0x170, 0x3, 0x25, 0x3, 0x25, 0x3, 0x25, 0x5, 0x25, 0x176, 
    0xa, 0x25, 0x3, 0x26, 0x3, 0x26, 0x3, 0x26, 0x3, 0x27, 0x3, 0x27, 0x3, 
    0x27, 0x3, 0x28, 0x3, 0x28, 0x3, 0x28, 0x3, 0x29, 0x3, 0x29, 0x3, 0x29, 
    0x3, 0x2a, 0x3, 0x2a, 0x3, 0x2a, 0x3, 0x2a, 0x3, 0x2a, 0x3, 0x2a, 0x3, 
    0x2a, 0x3, 0x2a, 0x3, 0x2a, 0x5, 0x2a, 0x18d, 0xa, 0x2a, 0x3, 0x2b, 
    0x3, 0x2b, 0x3, 0x2b, 0x3, 0x2b, 0x3, 0x2b, 0x3, 0x2b, 0x3, 0x2b, 0x3, 
    0x2b, 0x3, 0x2b, 0x3, 0x2b, 0x3, 0x2b, 0x3, 0x2b, 0x3, 0x2b, 0x5, 0x2b, 
    0x19c, 0xa, 0x2b, 0x3, 0x2c, 0x3, 0x2c, 0x3, 0x2c, 0x2, 0x2, 0x2d, 0x2, 
    0x4, 0x6, 0x8, 0xa, 0xc, 0xe, 0x10, 0x12, 0x14, 0x16, 0x18, 0x1a, 0x1c, 
    0x1e, 0x20, 0x22, 0x24, 0x26, 0x28, 0x2a, 0x2c, 0x2e, 0x30, 0x32, 0x34, 
    0x36, 0x38, 0x3a, 0x3c, 0x3e, 0x40, 0x42, 0x44, 0x46, 0x48, 0x4a, 0x4c, 
    0x4e, 0x50, 0x52, 0x54, 0x56, 0x2, 0x8, 0x3, 0x2, 0xa, 0xe, 0x4, 0x2, 
    0x4, 0x4, 0x11, 0x11, 0x4, 0x2, 0x36, 0x36, 0x38, 0x38, 0x3, 0x2, 0x36, 
    0x38, 0x4, 0x2, 0x22, 0x22, 0x26, 0x26, 0x3, 0x2, 0x38, 0x39, 0x2, 0x1c0, 
    0x2, 0x5b, 0x3, 0x2, 0x2, 0x2, 0x4, 0x8a, 0x3, 0x2, 0x2, 0x2, 0x6, 0x8c, 
    0x3, 0x2, 0x2, 0x2, 0x8, 0x93, 0x3, 0x2, 0x2, 0x2, 0xa, 0x9d, 0x3, 0x2, 
    0x2, 0x2, 0xc, 0xa4, 0x3, 0x2, 0x2, 0x2, 0xe, 0xac, 0x3, 0x2, 0x2, 0x2, 
    0x10, 0xb1, 0x3, 0x2, 0x2, 0x2, 0x12, 0xb9, 0x3, 0x2, 0x2, 0x2, 0x14, 
    0xbf, 0x3, 0x2, 0x2, 0x2, 0x16, 0xc4, 0x3, 0x2, 0x2, 0x2, 0x18, 0xcb, 
    0x3, 0x2, 0x2, 0x2, 0x1a, 0xd0, 0x3, 0x2, 0x2, 0x2, 0x1c, 0xd6, 0x3, 
    0x2, 0x2, 0x2, 0x1e, 0xdc, 0x3, 0x2, 0x2, 0x2, 0x20, 0xe5, 0x3, 0x2, 
    0x2, 0x2, 0x22, 0xff, 0x3, 0x2, 0x2, 0x2, 0x24, 0x107, 0x3, 0x2, 0x2, 
    0x2, 0x26, 0x10e, 0x3, 0x2, 0x2, 0x2, 0x28, 0x118, 0x3, 0x2, 0x2, 0x2, 
    0x2a, 0x11f, 0x3, 0x2, 0x2, 0x2, 0x2c, 0x128, 0x3, 0x2, 0x2, 0x2, 0x2e, 
    0x131, 0x3, 0x2, 0x2, 0x2, 0x30, 0x13a, 0x3, 0x2, 0x2, 0x2, 0x32, 0x140, 
    0x3, 0x2, 0x2, 0x2, 0x34, 0x142, 0x3, 0x2, 0x2, 0x2, 0x36, 0x14c, 0x3, 
    0x2, 0x2, 0x2, 0x38, 0x152, 0x3, 0x2, 0x2, 0x2, 0x3a, 0x157, 0x3, 0x2, 
    0x2, 0x2, 0x3c, 0x15d, 0x3, 0x2, 0x2, 0x2, 0x3e, 0x160, 0x3, 0x2, 0x2, 
    0x2, 0x40, 0x163, 0x3, 0x2, 0x2, 0x2, 0x42, 0x166, 0x3, 0x2, 0x2, 0x2, 
    0x44, 0x169, 0x3, 0x2, 0x2, 0x2, 0x46, 0x16c, 0x3, 0x2, 0x2, 0x2, 0x48, 
    0x172, 0x3, 0x2, 0x2, 0x2, 0x4a, 0x177, 0x3, 0x2, 0x2, 0x2, 0x4c, 0x17a, 
    0x3, 0x2, 0x2, 0x2, 0x4e, 0x17d, 0x3, 0x2, 0x2, 0x2, 0x50, 0x180, 0x3, 
    0x2, 0x2, 0x2, 0x52, 0x183, 0x3, 0x2, 0x2, 0x2, 0x54, 0x18e, 0x3, 0x2, 
    0x2, 0x2, 0x56, 0x19d, 0x3, 0x2, 0x2, 0x2, 0x58, 0x5a, 0x7, 0x3e, 0x2, 
    0x2, 0x59, 0x58, 0x3, 0x2, 0x2, 0x2, 0x5a, 0x5d, 0x3, 0x2, 0x2, 0x2, 
    0x5b, 0x59, 0x3, 0x2, 0x2, 0x2, 0x5b, 0x5c, 0x3, 0x2, 0x2, 0x2, 0x5c, 
    0x67, 0x3, 0x2, 0x2, 0x2, 0x5d, 0x5b, 0x3, 0x2, 0x2, 0x2, 0x5e, 0x65, 
    0x5, 0x4, 0x3, 0x2, 0x5f, 0x61, 0x7, 0x3e, 0x2, 0x2, 0x60, 0x5f, 0x3, 
    0x2, 0x2, 0x2, 0x61, 0x62, 0x3, 0x2, 0x2, 0x2, 0x62, 0x60, 0x3, 0x2, 
    0x2, 0x2, 0x62, 0x63, 0x3, 0x2, 0x2, 0x2, 0x63, 0x66, 0x3, 0x2, 0x2, 
    0x2, 0x64, 0x66, 0x7, 0x2, 0x2, 0x3, 0x65, 0x60, 0x3, 0x2, 0x2, 0x2, 
    0x65, 0x64, 0x3, 0x2, 0x2, 0x2, 0x66, 0x68, 0x3, 0x2, 0x2, 0x2, 0x67, 
    0x5e, 0x3, 0x2, 0x2, 0x2, 0x68, 0x69, 0x3, 0x2, 0x2, 0x2, 0x69, 0x67, 
    0x3, 0x2, 0x2, 0x2, 0x69, 0x6a, 0x3, 0x2, 0x2, 0x2, 0x6a, 0x3, 0x3, 
    0x2, 0x2, 0x2, 0x6b, 0x8b, 0x5, 0x6, 0x4, 0x2, 0x6c, 0x8b, 0x5, 0x8, 
    0x5, 0x2, 0x6d, 0x8b, 0x5, 0xa, 0x6, 0x2, 0x6e, 0x8b, 0x5, 0xe, 0x8, 
    0x2, 0x6f, 0x8b, 0x5, 0x10, 0x9, 0x2, 0x70, 0x8b, 0x5, 0xc, 0x7, 0x2, 
    0x71, 0x8b, 0x5, 0x1a, 0xe, 0x2, 0x72, 0x8b, 0x5, 0x1c, 0xf, 0x2, 0x73, 
    0x8b, 0x5, 0x1e, 0x10, 0x2, 0x74, 0x8b, 0x5, 0x12, 0xa, 0x2, 0x75, 0x8b, 
    0x5, 0x14, 0xb, 0x2, 0x76, 0x8b, 0x5, 0x16, 0xc, 0x2, 0x77, 0x8b, 0x5, 
    0x18, 0xd, 0x2, 0x78, 0x8b, 0x5, 0x20, 0x11, 0x2, 0x79, 0x8b, 0x5, 0x34, 
    0x1b, 0x2, 0x7a, 0x8b, 0x5, 0x36, 0x1c, 0x2, 0x7b, 0x8b, 0x5, 0x38, 
    0x1d, 0x2, 0x7c, 0x8b, 0x5, 0x3a, 0x1e, 0x2, 0x7d, 0x8b, 0x5, 0x3c, 
    0x1f, 0x2, 0x7e, 0x8b, 0x5, 0x3e, 0x20, 0x2, 0x7f, 0x8b, 0x5, 0x40, 
    0x21, 0x2, 0x80, 0x8b, 0x5, 0x42, 0x22, 0x2, 0x81, 0x8b, 0x5, 0x44, 
    0x23, 0x2, 0x82, 0x8b, 0x5, 0x46, 0x24, 0x2, 0x83, 0x8b, 0x5, 0x48, 
    0x25, 0x2, 0x84, 0x8b, 0x5, 0x4a, 0x26, 0x2, 0x85, 0x8b, 0x5, 0x4c, 
    0x27, 0x2, 0x86, 0x8b, 0x5, 0x4e, 0x28, 0x2, 0x87, 0x8b, 0x5, 0x50, 
    0x29, 0x2, 0x88, 0x8b, 0x5, 0x52, 0x2a, 0x2, 0x89, 0x8b, 0x5, 0x54, 
    0x2b, 0x2, 0x8a, 0x6b, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x6c, 0x3, 0x2, 0x2, 
    0x2, 0x8a, 0x6d, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x6e, 0x3, 0x2, 0x2, 0x2, 
    0x8a, 0x6f, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x70, 0x3, 0x2, 0x2, 0x2, 0x8a, 
    0x71, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x72, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x73, 
    0x3, 0x2, 0x2, 0x2, 0x8a, 0x74, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x75, 0x3, 
    0x2, 0x2, 0x2, 0x8a, 0x76, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x77, 0x3, 0x2, 
    0x2, 0x2, 0x8a, 0x78, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x79, 0x3, 0x2, 0x2, 
    0x2, 0x8a, 0x7a, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x7b, 0x3, 0x2, 0x2, 0x2, 
    0x8a, 0x7c, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x7d, 0x3, 0x2, 0x2, 0x2, 0x8a, 
    0x7e, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x7f, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x80, 
    0x3, 0x2, 0x2, 0x2, 0x8a, 0x81, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x82, 0x3, 
    0x2, 0x2, 0x2, 0x8a, 0x83, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x84, 0x3, 0x2, 
    0x2, 0x2, 0x8a, 0x85, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x86, 0x3, 0x2, 0x2, 
    0x2, 0x8a, 0x87, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x88, 0x3, 0x2, 0x2, 0x2, 
    0x8a, 0x89, 0x3, 0x2, 0x2, 0x2, 0x8b, 0x5, 0x3, 0x2, 0x2, 0x2, 0x8c, 
    0x90, 0x7, 0x3c, 0x2, 0x2, 0x8d, 0x8f, 0x7, 0x40, 0x2, 0x2, 0x8e, 0x8d, 
    0x3, 0x2, 0x2, 0x2, 0x8f, 0x92, 0x3, 0x2, 0x2, 0x2, 0x90, 0x8e, 0x3, 
    0x2, 0x2, 0x2, 0x90, 0x91, 0x3, 0x2, 0x2, 0x2, 0x91, 0x7, 0x3, 0x2, 
    0x2, 0x2, 0x92, 0x90, 0x3, 0x2, 0x2, 0x2, 0x93, 0x95, 0x7, 0x3c, 0x2, 
    0x2, 0x94, 0x96, 0x7, 0x3, 0x2, 0x2, 0x95, 0x94, 0x3, 0x2, 0x2, 0x2, 
    0x95, 0x96, 0x3, 0x2, 0x2, 0x2, 0x96, 0x9a, 0x3, 0x2, 0x2, 0x2, 0x97, 
    0x99, 0x7, 0x40, 0x2, 0x2, 0x98, 0x97, 0x3, 0x2, 0x2, 0x2, 0x99, 0x9c, 
    0x3, 0x2, 0x2, 0x2, 0x9a, 0x98, 0x3, 0x2, 0x2, 0x2, 0x9a, 0x9b, 0x3, 
    0x2, 0x2, 0x2, 0x9b, 0x9, 0x3, 0x2, 0x2, 0x2, 0x9c, 0x9a, 0x3, 0x2, 
    0x2, 0x2, 0x9d, 0x9e, 0x7, 0x4, 0x2, 0x2, 0x9e, 0x9f, 0x5, 0x56, 0x2c, 
    0x2, 0x9f, 0xa0, 0x5, 0x56, 0x2c, 0x2, 0xa0, 0xa2, 0x5, 0x56, 0x2c, 
    0x2, 0xa1, 0xa3, 0x5, 0x56, 0x2c, 0x2, 0xa2, 0xa1, 0x3, 0x2, 0x2, 0x2, 
    0xa2, 0xa3, 0x3, 0x2, 0x2, 0x2, 0xa3, 0xb, 0x3, 0x2, 0x2, 0x2, 0xa4, 
    0xa5, 0x7, 0x5, 0x2, 0x2, 0xa5, 0xa7, 0x5, 0x56, 0x2c, 0x2, 0xa6, 0xa8, 
    0x5, 0x56, 0x2c, 0x2, 0xa7, 0xa6, 0x3, 0x2, 0x2, 0x2, 0xa7, 0xa8, 0x3, 
    0x2, 0x2, 0x2, 0xa8, 0xaa, 0x3, 0x2, 0x2, 0x2, 0xa9, 0xab, 0x5, 0x56, 
    0x2c, 0x2, 0xaa, 0xa9, 0x3, 0x2, 0x2, 0x2, 0xaa, 0xab, 0x3, 0x2, 0x2, 
    0x2, 0xab, 0xd, 0x3, 0x2, 0x2, 0x2, 0xac, 0xad, 0x7, 0x6, 0x2, 0x2, 
    0xad, 0xae, 0x5, 0x56, 0x2c, 0x2, 0xae, 0xaf, 0x5, 0x56, 0x2c, 0x2, 
    0xaf, 0xb0, 0x5, 0x56, 0x2c, 0x2, 0xb0, 0xf, 0x3, 0x2, 0x2, 0x2, 0xb1, 
    0xb2, 0x7, 0x7, 0x2, 0x2, 0xb2, 0xb4, 0x5, 0x56, 0x2c, 0x2, 0xb3, 0xb5, 
    0x5, 0x56, 0x2c, 0x2, 0xb4, 0xb3, 0x3, 0x2, 0x2, 0x2, 0xb4, 0xb5, 0x3, 
    0x2, 0x2, 0x2, 0xb5, 0xb7, 0x3, 0x2, 0x2, 0x2, 0xb6, 0xb8, 0x5, 0x56, 
    0x2c, 0x2, 0xb7, 0xb6, 0x3, 0x2, 0x2, 0x2, 0xb7, 0xb8, 0x3, 0x2, 0x2, 
    0x2, 0xb8, 0x11, 0x3, 0x2, 0x2, 0x2, 0xb9, 0xbb, 0x7, 0x8, 0x2, 0x2, 
    0xba, 0xbc, 0x7, 0x9, 0x2, 0x2, 0xbb, 0xba, 0x3, 0x2, 0x2, 0x2, 0xbb, 
    0xbc, 0x3, 0x2, 0x2, 0x2, 0xbc, 0xbd, 0x3, 0x2, 0x2, 0x2, 0xbd, 0xbe, 
    0x9, 0x2, 0x2, 0x2, 0xbe, 0x13, 0x3, 0x2, 0x2, 0x2, 0xbf, 0xc0, 0x7, 
    0xf, 0x2, 0x2, 0xc0, 0xc2, 0x7, 0x38, 0x2, 0x2, 0xc1, 0xc3, 0x7, 0x38, 
    0x2, 0x2, 0xc2, 0xc1, 0x3, 0x2, 0x2, 0x2, 0xc2, 0xc3, 0x3, 0x2, 0x2, 
    0x2, 0xc3, 0x15, 0x3, 0x2, 0x2, 0x2, 0xc4, 0xc5, 0x7, 0x10, 0x2, 0x2, 
    0xc5, 0xc7, 0x9, 0x3, 0x2, 0x2, 0xc6, 0xc8, 0x5, 0x56, 0x2c, 0x2, 0xc7, 
    0xc6, 0x3, 0x2, 0x2, 0x2, 0xc8, 0xc9, 0x3, 0x2, 0x2, 0x2, 0xc9, 0xc7, 
    0x3, 0x2, 0x2, 0x2, 0xc9, 0xca, 0x3, 0x2, 0x2, 0x2, 0xca, 0x17, 0x3, 
    0x2, 0x2, 0x2, 0xcb, 0xcc, 0x7, 0x12, 0x2, 0x2, 0xcc, 0xce, 0x7, 0x38, 
    0x2, 0x2, 0xcd, 0xcf, 0x7, 0x38, 0x2, 0x2, 0xce, 0xcd, 0x3, 0x2, 0x2, 
    0x2, 0xce, 0xcf, 0x3, 0x2, 0x2, 0x2, 0xcf, 0x19, 0x3, 0x2, 0x2, 0x2, 
    0xd0, 0xd2, 0x7, 0x13, 0x2, 0x2, 0xd1, 0xd3, 0x7, 0x38, 0x2, 0x2, 0xd2, 
    0xd1, 0x3, 0x2, 0x2, 0x2, 0xd3, 0xd4, 0x3, 0x2, 0x2, 0x2, 0xd4, 0xd2, 
    0x3, 0x2, 0x2, 0x2, 0xd4, 0xd5, 0x3, 0x2, 0x2, 0x2, 0xd5, 0x1b, 0x3, 
    0x2, 0x2, 0x2, 0xd6, 0xd8, 0x7, 0x14, 0x2, 0x2, 0xd7, 0xd9, 0x9, 0x4, 
    0x2, 0x2, 0xd8, 0xd7, 0x3, 0x2, 0x2, 0x2, 0xd9, 0xda, 0x3, 0x2, 0x2, 
    0x2, 0xda, 0xd8, 0x3, 0x2, 0x2, 0x2, 0xda, 0xdb, 0x3, 0x2, 0x2, 0x2, 
    0xdb, 0x1d, 0x3, 0x2, 0x2, 0x2, 0xdc, 0xde, 0x7, 0x15, 0x2, 0x2, 0xdd, 
    0xdf, 0x9, 0x5, 0x2, 0x2, 0xde, 0xdd, 0x3, 0x2, 0x2, 0x2, 0xdf, 0xe0, 
    0x3, 0x2, 0x2, 0x2, 0xe0, 0xde, 0x3, 0x2, 0x2, 0x2, 0xe0, 0xe1, 0x3, 
    0x2, 0x2, 0x2, 0xe1, 0x1f, 0x3, 0x2, 0x2, 0x2, 0xe2, 0xe6, 0x5, 0x22, 
    0x12, 0x2, 0xe3, 0xe6, 0x5, 0x24, 0x13, 0x2, 0xe4, 0xe6, 0x5, 0x26, 
    0x14, 0x2, 0xe5, 0xe2, 0x3, 0x2, 0x2, 0x2, 0xe5, 0xe3, 0x3, 0x2, 0x2, 
    0x2, 0xe5, 0xe4, 0x3, 0x2, 0x2, 0x2, 0xe6, 0xe8, 0x3, 0x2, 0x2, 0x2, 
    0xe7, 0xe9, 0x7, 0x3e, 0x2, 0x2, 0xe8, 0xe7, 0x3, 0x2, 0x2, 0x2, 0xe9, 
    0xea, 0x3, 0x2, 0x2, 0x2, 0xea, 0xe8, 0x3, 0x2, 0x2, 0x2, 0xea, 0xeb, 
    0x3, 0x2, 0x2, 0x2, 0xeb, 0xfa, 0x3, 0x2, 0x2, 0x2, 0xec, 0xf2, 0x5, 
    0x28, 0x15, 0x2, 0xed, 0xf2, 0x5, 0x2a, 0x16, 0x2, 0xee, 0xf2, 0x5, 
    0x2c, 0x17, 0x2, 0xef, 0xf2, 0x5, 0x2e, 0x18, 0x2, 0xf0, 0xf2, 0x5, 
    0x30, 0x19, 0x2, 0xf1, 0xec, 0x3, 0x2, 0x2, 0x2, 0xf1, 0xed, 0x3, 0x2, 
    0x2, 0x2, 0xf1, 0xee, 0x3, 0x2, 0x2, 0x2, 0xf1, 0xef, 0x3, 0x2, 0x2, 
    0x2, 0xf1, 0xf0, 0x3, 0x2, 0x2, 0x2, 0xf2, 0xf4, 0x3, 0x2, 0x2, 0x2, 
    0xf3, 0xf5, 0x7, 0x3e, 0x2, 0x2, 0xf4, 0xf3, 0x3, 0x2, 0x2, 0x2, 0xf5, 
    0xf6, 0x3, 0x2, 0x2, 0x2, 0xf6, 0xf4, 0x3, 0x2, 0x2, 0x2, 0xf6, 0xf7, 
    0x3, 0x2, 0x2, 0x2, 0xf7, 0xf9, 0x3, 0x2, 0x2, 0x2, 0xf8, 0xf1, 0x3, 
    0x2, 0x2, 0x2, 0xf9, 0xfc, 0x3, 0x2, 0x2, 0x2, 0xfa, 0xf8, 0x3, 0x2, 
    0x2, 0x2, 0xfa, 0xfb, 0x3, 0x2, 0x2, 0x2, 0xfb, 0xfd, 0x3, 0x2, 0x2, 
    0x2, 0xfc, 0xfa, 0x3, 0x2, 0x2, 0x2, 0xfd, 0xfe, 0x5, 0x32, 0x1a, 0x2, 
    0xfe, 0x21, 0x3, 0x2, 0x2, 0x2, 0xff, 0x100, 0x7, 0x16, 0x2, 0x2, 0x100, 
    0x101, 0x5, 0x56, 0x2c, 0x2, 0x101, 0x103, 0x5, 0x56, 0x2c, 0x2, 0x102, 
    0x104, 0x7, 0x38, 0x2, 0x2, 0x103, 0x102, 0x3, 0x2, 0x2, 0x2, 0x104, 
    0x105, 0x3, 0x2, 0x2, 0x2, 0x105, 0x103, 0x3, 0x2, 0x2, 0x2, 0x105, 
    0x106, 0x3, 0x2, 0x2, 0x2, 0x106, 0x23, 0x3, 0x2, 0x2, 0x2, 0x107, 0x108, 
    0x7, 0x17, 0x2, 0x2, 0x108, 0x10a, 0x7, 0x38, 0x2, 0x2, 0x109, 0x10b, 
    0x7, 0x38, 0x2, 0x2, 0x10a, 0x109, 0x3, 0x2, 0x2, 0x2, 0x10b, 0x10c, 
    0x3, 0x2, 0x2, 0x2, 0x10c, 0x10a, 0x3, 0x2, 0x2, 0x2, 0x10c, 0x10d, 
    0x3, 0x2, 0x2, 0x2, 0x10d, 0x25, 0x3, 0x2, 0x2, 0x2, 0x10e, 0x10f, 0x7, 
    0x18, 0x2, 0x2, 0x10f, 0x110, 0x5, 0x56, 0x2c, 0x2, 0x110, 0x111, 0x5, 
    0x56, 0x2c, 0x2, 0x111, 0x112, 0x5, 0x56, 0x2c, 0x2, 0x112, 0x114, 0x5, 
    0x56, 0x2c, 0x2, 0x113, 0x115, 0x9, 0x5, 0x2, 0x2, 0x114, 0x113, 0x3, 
    0x2, 0x2, 0x2, 0x115, 0x116, 0x3, 0x2, 0x2, 0x2, 0x116, 0x114, 0x3, 
    0x2, 0x2, 0x2, 0x116, 0x117, 0x3, 0x2, 0x2, 0x2, 0x117, 0x27, 0x3, 0x2, 
    0x2, 0x2, 0x118, 0x119, 0x7, 0x19, 0x2, 0x2, 0x119, 0x11b, 0x9, 0x3, 
    0x2, 0x2, 0x11a, 0x11c, 0x5, 0x56, 0x2c, 0x2, 0x11b, 0x11a, 0x3, 0x2, 
    0x2, 0x2, 0x11c, 0x11d, 0x3, 0x2, 0x2, 0x2, 0x11d, 0x11b, 0x3, 0x2, 
    0x2, 0x2, 0x11d, 0x11e, 0x3, 0x2, 0x2, 0x2, 0x11e, 0x29, 0x3, 0x2, 0x2, 
    0x2, 0x11f, 0x124, 0x7, 0x1a, 0x2, 0x2, 0x120, 0x121, 0x5, 0x56, 0x2c, 
    0x2, 0x121, 0x122, 0x5, 0x56, 0x2c, 0x2, 0x122, 0x123, 0x7, 0x38, 0x2, 
    0x2, 0x123, 0x125, 0x3, 0x2, 0x2, 0x2, 0x124, 0x120, 0x3, 0x2, 0x2, 
    0x2, 0x125, 0x126, 0x3, 0x2, 0x2, 0x2, 0x126, 0x124, 0x3, 0x2, 0x2, 
    0x2, 0x126, 0x127, 0x3, 0x2, 0x2, 0x2, 0x127, 0x2b, 0x3, 0x2, 0x2, 0x2, 
    0x128, 0x12d, 0x7, 0x1b, 0x2, 0x2, 0x129, 0x12a, 0x5, 0x56, 0x2c, 0x2, 
    0x12a, 0x12b, 0x5, 0x56, 0x2c, 0x2, 0x12b, 0x12c, 0x7, 0x38, 0x2, 0x2, 
    0x12c, 0x12e, 0x3, 0x2, 0x2, 0x2, 0x12d, 0x129, 0x3, 0x2, 0x2, 0x2, 
    0x12e, 0x12f, 0x3, 0x2, 0x2, 0x2, 0x12f, 0x12d, 0x3, 0x2, 0x2, 0x2, 
    0x12f, 0x130, 0x3, 0x2, 0x2, 0x2, 0x130, 0x2d, 0x3, 0x2, 0x2, 0x2, 0x131, 
    0x136, 0x7, 0x1c, 0x2, 0x2, 0x132, 0x133, 0x5, 0x56, 0x2c, 0x2, 0x133, 
    0x134, 0x5, 0x56, 0x2c, 0x2, 0x134, 0x135, 0x7, 0x38, 0x2, 0x2, 0x135, 
    0x137, 0x3, 0x2, 0x2, 0x2, 0x136, 0x132, 0x3, 0x2, 0x2, 0x2, 0x137, 
    0x138, 0x3, 0x2, 0x2, 0x2, 0x138, 0x136, 0x3, 0x2, 0x2, 0x2, 0x138, 
    0x139, 0x3, 0x2, 0x2, 0x2, 0x139, 0x2f, 0x3, 0x2, 0x2, 0x2, 0x13a, 0x13c, 
    0x7, 0x1d, 0x2, 0x2, 0x13b, 0x13d, 0x7, 0x38, 0x2, 0x2, 0x13c, 0x13b, 
    0x3, 0x2, 0x2, 0x2, 0x13d, 0x13e, 0x3, 0x2, 0x2, 0x2, 0x13e, 0x13c, 
    0x3, 0x2, 0x2, 0x2, 0x13e, 0x13f, 0x3, 0x2, 0x2, 0x2, 0x13f, 0x31, 0x3, 
    0x2, 0x2, 0x2, 0x140, 0x141, 0x7, 0x1e, 0x2, 0x2, 0x141, 0x33, 0x3, 
    0x2, 0x2, 0x2, 0x142, 0x143, 0x7, 0x1f, 0x2, 0x2, 0x143, 0x144, 0x7, 
    0x38, 0x2, 0x2, 0x144, 0x145, 0x5, 0x56, 0x2c, 0x2, 0x145, 0x146, 0x5, 
    0x56, 0x2c, 0x2, 0x146, 0x147, 0x7, 0x38, 0x2, 0x2, 0x147, 0x148, 0x7, 
    0x38, 0x2, 0x2, 0x148, 0x149, 0x5, 0x56, 0x2c, 0x2, 0x149, 0x14a, 0x5, 
    0x56, 0x2c, 0x2, 0x14a, 0x14b, 0x7, 0x38, 0x2, 0x2, 0x14b, 0x35, 0x3, 
    0x2, 0x2, 0x2, 0x14c, 0x14e, 0x7, 0x20, 0x2, 0x2, 0x14d, 0x14f, 0x7, 
    0x3b, 0x2, 0x2, 0x14e, 0x14d, 0x3, 0x2, 0x2, 0x2, 0x14f, 0x150, 0x3, 
    0x2, 0x2, 0x2, 0x150, 0x14e, 0x3, 0x2, 0x2, 0x2, 0x150, 0x151, 0x3, 
    0x2, 0x2, 0x2, 0x151, 0x37, 0x3, 0x2, 0x2, 0x2, 0x152, 0x155, 0x7, 0x21, 
    0x2, 0x2, 0x153, 0x156, 0x7, 0x38, 0x2, 0x2, 0x154, 0x156, 0x7, 0x22, 
    0x2, 0x2, 0x155, 0x153, 0x3, 0x2, 0x2, 0x2, 0x155, 0x154, 0x3, 0x2, 
    0x2, 0x2, 0x156, 0x39, 0x3, 0x2, 0x2, 0x2, 0x157, 0x15b, 0x7, 0x23, 
    0x2, 0x2, 0x158, 0x159, 0x7, 0x38, 0x2, 0x2, 0x159, 0x15c, 0x5, 0x56, 
    0x2c, 0x2, 0x15a, 0x15c, 0x7, 0x22, 0x2, 0x2, 0x15b, 0x158, 0x3, 0x2, 
    0x2, 0x2, 0x15b, 0x15a, 0x3, 0x2, 0x2, 0x2, 0x15c, 0x3b, 0x3, 0x2, 0x2, 
    0x2, 0x15d, 0x15e, 0x7, 0x24, 0x2, 0x2, 0x15e, 0x15f, 0x7, 0x3b, 0x2, 
    0x2, 0x15f, 0x3d, 0x3, 0x2, 0x2, 0x2, 0x160, 0x161, 0x7, 0x25, 0x2, 
    0x2, 0x161, 0x162, 0x9, 0x6, 0x2, 0x2, 0x162, 0x3f, 0x3, 0x2, 0x2, 0x2, 
    0x163, 0x164, 0x7, 0x27, 0x2, 0x2, 0x164, 0x165, 0x9, 0x6, 0x2, 0x2, 
    0x165, 0x41, 0x3, 0x2, 0x2, 0x2, 0x166, 0x167, 0x7, 0x28, 0x2, 0x2, 
    0x167, 0x168, 0x9, 0x6, 0x2, 0x2, 0x168, 0x43, 0x3, 0x2, 0x2, 0x2, 0x169, 
    0x16a, 0x7, 0x29, 0x2, 0x2, 0x16a, 0x16b, 0x7, 0x38, 0x2, 0x2, 0x16b, 
    0x45, 0x3, 0x2, 0x2, 0x2, 0x16c, 0x16e, 0x7, 0x2a, 0x2, 0x2, 0x16d, 
    0x16f, 0x7, 0x3c, 0x2, 0x2, 0x16e, 0x16d, 0x3, 0x2, 0x2, 0x2, 0x16f, 
    0x170, 0x3, 0x2, 0x2, 0x2, 0x170, 0x16e, 0x3, 0x2, 0x2, 0x2, 0x170, 
    0x171, 0x3, 0x2, 0x2, 0x2, 0x171, 0x47, 0x3, 0x2, 0x2, 0x2, 0x172, 0x175, 
    0x7, 0x2b, 0x2, 0x2, 0x173, 0x176, 0x7, 0x3b, 0x2, 0x2, 0x174, 0x176, 
    0x7, 0x22, 0x2, 0x2, 0x175, 0x173, 0x3, 0x2, 0x2, 0x2, 0x175, 0x174, 
    0x3, 0x2, 0x2, 0x2, 0x176, 0x49, 0x3, 0x2, 0x2, 0x2, 0x177, 0x178, 0x7, 
    0x2c, 0x2, 0x2, 0x178, 0x179, 0x7, 0x3c, 0x2, 0x2, 0x179, 0x4b, 0x3, 
    0x2, 0x2, 0x2, 0x17a, 0x17b, 0x7, 0x2d, 0x2, 0x2, 0x17b, 0x17c, 0x7, 
    0x3b, 0x2, 0x2, 0x17c, 0x4d, 0x3, 0x2, 0x2, 0x2, 0x17d, 0x17e, 0x7, 
    0x2e, 0x2, 0x2, 0x17e, 0x17f, 0x7, 0x3c, 0x2, 0x2, 0x17f, 0x4f, 0x3, 
    0x2, 0x2, 0x2, 0x180, 0x181, 0x7, 0x2f, 0x2, 0x2, 0x181, 0x182, 0x7, 
    0x3c, 0x2, 0x2, 0x182, 0x51, 0x3, 0x2, 0x2, 0x2, 0x183, 0x18c, 0x7, 
    0x30, 0x2, 0x2, 0x184, 0x185, 0x7, 0x31, 0x2, 0x2, 0x185, 0x18d, 0x5, 
    0x56, 0x2c, 0x2, 0x186, 0x187, 0x7, 0x32, 0x2, 0x2, 0x187, 0x18d, 0x5, 
    0x56, 0x2c, 0x2, 0x188, 0x189, 0x7, 0x16, 0x2, 0x2, 0x189, 0x18a, 0x5, 
    0x56, 0x2c, 0x2, 0x18a, 0x18b, 0x5, 0x56, 0x2c, 0x2, 0x18b, 0x18d, 0x3, 
    0x2, 0x2, 0x2, 0x18c, 0x184, 0x3, 0x2, 0x2, 0x2, 0x18c, 0x186, 0x3, 
    0x2, 0x2, 0x2, 0x18c, 0x188, 0x3, 0x2, 0x2, 0x2, 0x18d, 0x53, 0x3, 0x2, 
    0x2, 0x2, 0x18e, 0x19b, 0x7, 0x33, 0x2, 0x2, 0x18f, 0x190, 0x7, 0x34, 
    0x2, 0x2, 0x190, 0x191, 0x5, 0x56, 0x2c, 0x2, 0x191, 0x192, 0x5, 0x56, 
    0x2c, 0x2, 0x192, 0x19c, 0x3, 0x2, 0x2, 0x2, 0x193, 0x194, 0x7, 0x35, 
    0x2, 0x2, 0x194, 0x19c, 0x5, 0x56, 0x2c, 0x2, 0x195, 0x196, 0x7, 0x32, 
    0x2, 0x2, 0x196, 0x19c, 0x5, 0x56, 0x2c, 0x2, 0x197, 0x198, 0x7, 0x16, 
    0x2, 0x2, 0x198, 0x199, 0x5, 0x56, 0x2c, 0x2, 0x199, 0x19a, 0x5, 0x56, 
    0x2c, 0x2, 0x19a, 0x19c, 0x3, 0x2, 0x2, 0x2, 0x19b, 0x18f, 0x3, 0x2, 
    0x2, 0x2, 0x19b, 0x193, 0x3, 0x2, 0x2, 0x2, 0x19b, 0x195, 0x3, 0x2, 
    0x2, 0x2, 0x19b, 0x197, 0x3, 0x2, 0x2, 0x2, 0x19c, 0x55, 0x3, 0x2, 0x2, 
    0x2, 0x19d, 0x19e, 0x9, 0x7, 0x2, 0x2, 0x19e, 0x57, 0x3, 0x2, 0x2, 0x2, 
    0x2a, 0x5b, 0x62, 0x65, 0x69, 0x8a, 0x90, 0x95, 0x9a, 0xa2, 0xa7, 0xaa, 
    0xb4, 0xb7, 0xbb, 0xc2, 0xc9, 0xce, 0xd4, 0xda, 0xe0, 0xe5, 0xea, 0xf1, 
    0xf6, 0xfa, 0x105, 0x10c, 0x116, 0x11d, 0x126, 0x12f, 0x138, 0x13e, 
    0x150, 0x155, 0x15b, 0x170, 0x175, 0x18c, 0x19b, 
  };

  atn::ATNDeserializer deserializer;
  _atn = deserializer.deserialize(_serializedATN);

  size_t count = _atn.getNumberOfDecisions();
  _decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    _decisionToDFA.emplace_back(_atn.getDecisionState(i), i);
  }
}

WavefrontOBJParser::Initializer WavefrontOBJParser::_init;
