#include "precompiled.hpp"

#include "simulation/simulation.hpp"
#include "loaders/objLoader.hpp"
#include "datastructure/grid.hpp"
#include "Engine.hpp"

bool LIA::Simulation::init() {
    LIA_info("Init simulation");
    _objManager = &(LIA::Engine::getInstance().getObjectManager());
    _eventManager = &(LIA::Engine::getInstance().getEventManager());
    _overlayManager = &(LIA::Engine::getInstance().getOverlayManager());

    _state = LIA_SIM_STATE::EMPTY;
    _gameState = LIA_GAME_STATE::RUNNING;
    _playerId = -1;
    return true;
}

void LIA::Simulation::reset() {
    _objManager->reset();
    _playerId = -1;
    _state = LIA_SIM_STATE::EMPTY;
    _gameState = LIA_GAME_STATE::RUNNING;
}

void LIA::Simulation::startLoading() {
    if (_state == LIA_SIM_STATE::LOADING) {
        return;
    }
    if (_state != LIA_SIM_STATE::ENDED && _state != LIA_SIM_STATE::EMPTY) {
        LIA_fatal("Simulation is in state when cannot start loading");
        LIA::Engine::getInstance().fatal();
        return;
    }
    reset();
    _state = LIA_SIM_STATE::LOADING;
}

bool LIA::Simulation::load(ShaderManager* shaderManager) {
    LIA_TRY
        if (_state == LIA_SIM_STATE::ENDED) {
            reset();
        }
        if (_state != LIA_SIM_STATE::EMPTY && _state != LIA_SIM_STATE::LOADING) {
            LIA_error("Simulation is already running. Cannot load.");
            return false;
        }
        _state = LIA_SIM_STATE::LOADING;
        _objManager->print();
        XmlLoader xmlLoader;
        XmlLoader::XmlData xmlData = xmlLoader.load("./data/simulation/scene.xml");
        for (auto [name, path]: xmlData.values) {
            XmlLoader::XmlNode xmlTypeNode = xmlLoader.getNode(xmlData, name);
            std::string type = xmlLoader.getString(xmlTypeNode, "type", "");
            if (type == "") {
                LIA_error_f("'type' attribute is missing for scene object '{}'. [grid, object, light]", name);
                return false;
            }
            if (type.compare("grid") == 0) {
                Grid grid;
                if (!grid.init(path)) {
                    LIA_error("Failed to initialize grid");
                    return false;
                }
                if (!grid.load(*_objManager)) {
                    LIA_error("Failed to create grid");
                    return false;
                }
            } else if (type.compare("object") == 0) {
                if (!_objManager->loadObject(path, "")) {
                    LIA_error(std::vformat("Failed to load object from path {}", std::make_format_args(path)));
                    return false;
                }
            } else if (type.compare("light") == 0) {
                LIA_trace("Reading light data");
                if (!loadLight(path)) {
                    LIA_error_f("Failed to laod light data from path {}", path);
                    return false;
                }            
            } else {
                LIA_trace_f("Unknown object type '{}'. Supported [grid, object, light]", type);
                return false;
            }
        }
        if (!_objManager->load(shaderManager)) {
            LIA_error("Failed to load objects");
            return false;
        }
        _state = LIA_SIM_STATE::LOADED;
        _gameState = LIA_GAME_STATE::RUNNING;
        _playerId = _objManager->getPlayer(-1);
        return true;
    LIA_CATCH_RETURN_FALSE
}

bool LIA::Simulation::animationUpdate(float deltaTime) {
    if (_state != LIA_SIM_STATE::RUNNING) {
        return true;
    }
    _objManager->animationUpdate(deltaTime);
    return true;
}

bool LIA::Simulation::update(AppWindow* appWindow, float deltaTime) {
    if (_state != LIA_SIM_STATE::RUNNING) {
        return true;
    }
    LIA_trace("Tick event trigger start");
        LIA::TickEvent tickEvent("game");
        _eventManager->handleEvent(tickEvent);
    LIA_trace("Tick event trigger end");
    return true;
}

LIA::Simulation::~Simulation() {
    LIA_trace("Destroying simulation");
}

void LIA::Simulation::passOverlay(Scene* overlay) {
    if (_state != LIA_SIM_STATE::RUNNING) {
        return;
    }
    LIA_TRY
        _overlayManager->pass(overlay);
    LIA_CATCH_EMPTY
}

void LIA::Simulation::setOverlay(Scene* overlay) {
    LIA_TRY
        _overlayManager->setScene(overlay);
    LIA_CATCH_EMPTY
}

void LIA::Simulation::passObjects(Scene* scene) {
    if (_state != LIA_SIM_STATE::RUNNING) {
        return;
    }
    LIA_TRY
        _objManager->pass(scene);
        LIA_trace("Pass objects event start");
            LIA::DrawPassEvent drawPassEvent("game");
            _eventManager->handleEvent(drawPassEvent);
        LIA_trace("Pass objects event end");
    LIA_CATCH_EMPTY
    LIA_TRY
        for (int indx = 0; indx < _lights.size(); indx++) {
            Light& _light = _lights[indx];
            if (_lightIds[indx] == -1) {
                _lightIds[indx] = scene->addLightSource();
            }
            Light& light = scene->getLight(_lightIds[indx]);
            VECTORS::copy(light._position, _light._position);
            VECTORS::copy(light._direction, _light._direction);
            copyColor(light._color, _light._color);
            light._type = _light._type;
            light._linear = _light._linear;
            light._quadratic = _light._quadratic;
            light._cutoff = _light._cutoff;
            light._intensity = _light._intensity;
            Scale scale = emptyScale();
            VECTORS::setAll(scale, 1.0f);
            if (light._type == LightType::POINT || light._type == LightType::FLASHLIGHT) {
                scene->addCube(light._position, scale, light._color);
            }
        }
    LIA_CATCH_EMPTY
}

bool LIA::Simulation::loadLight(std::string path) {
    LIA_TRY
        XmlLoader xmlLoader;
        XmlLoader::XmlData xmlLight = xmlLoader.load(path);
        LIA_trace("Reading position");
        Position position = xmlLoader.getPosition(xmlLight);
        LIA_trace("Reading direction");
        Direction direction = xmlLoader.getDirection(xmlLight);
        LIA_trace("Reading color");
        Color color = xmlLoader.getColor(xmlLight, "color");
        LIA_trace("Reading type");
        std::string type = xmlLoader.getString(xmlLight, "type"); 
        Light& _light = _lights.emplace_back();
        _lightIds.push_back(-1);
        if (type.compare("directional") == 0) {
            _light._type = LightType::DIRECTIONAL;
        }
        else if (type.compare("point") == 0) {
            _light._type = LightType::POINT;
        }
        else if (type.compare("flashlight") == 0) {
            _light._type = LightType::FLASHLIGHT;
        }
        else {
            LIA_warn("Light type not recognized. Setting directional type");
            _light._type = LightType::DIRECTIONAL;
        }
        VECTORS::copy(_light._position, position);
        VECTORS::copy(_light._direction, direction);
        copyColor(_light._color, color);
        _light._linear = xmlLoader.getFloat(xmlLight, "linear", 0.0);
        _light._quadratic = xmlLoader.getFloat(xmlLight, "quadratic", 0.0);
        _light._cutoff = xmlLoader.getFloat(xmlLight, "cufoff", 0.0);
        _light._intensity = xmlLoader.getFloat(xmlLight, "intensity", 1.0);
        LIA_debug_f("Light color {:.2f} x {:.2f} x {:.2f}", _light._color.r, _light._color.g, _light._color.b);
    LIA_CATCH_RETURN_FALSE
    return true;
}