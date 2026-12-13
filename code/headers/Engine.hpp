#ifndef LIA_ENGINE
#define LIA_ENGINE

#include "appWindow.hpp"
#include "simulation/simulation.hpp"
#include "terrain/Terrain.hpp"
#include "gui/gui.hpp"
#include "manager/shaderManager.hpp"
#include "manager/eventManager.hpp"
#include "manager/componentManager.hpp"
#include "manager/objectManager.hpp"
#include "manager/textureManager.hpp"
#include "manager/materialManager.hpp"
#include "manager/keybindingManager.hpp"
#include "manager/animationManager.hpp"
#include "manager/overlayManager.hpp"
#include "component/BaseGame.hpp"

#include "watcher/Watcher.hpp"
#include "counters/FpsCounter.hpp"
#include "counters/TimeCounter.hpp"

#include "windows/keyMappingWindow.hpp"
#include "windows/settingsWindow.hpp"
#include "windows/debugWindow.hpp"

namespace LIA
{
    class Engine {
        private:
            Watcher _watcher;
            AppWindow _window;
            Simulation _simulation;
            Gui _gui;
            
            ShaderManager _shaderManager;
            EventManager _eventManager;
            ComponentManager _componentManager;
            ObjectManager _objectManager;
            TextureManager _textureManager;
            MaterialManager _materialManager;
            KeybindingManager _keybindingManager;
            AnimationManager _animationManager;
            OverlayManager _overlayManager;

            Terrain _terrain;
            FpsCounter _fpsCounter;
            BaseGame* _game = nullptr;

            KeyMappingWindow _keyMappingWindow;
            SettingsWindow _settingsWindow;
            DebugWindow _debugWindow;

            TimeCounter _counterDraw;
            TimeCounter _counterUpdate;

            bool registerEventHandlers();
            bool handleGui(Event& event);
            bool handleGameState(Event&);
            bool exit();

            bool init();
            bool initEngineComponents();
            bool load();
            bool update();
            void draw();
            bool isExit();
        public:
            Engine();

            bool initImplementation(Component*);
            void run();
            void disableSimulationControls();
            void enableSimulationControls();
            void fatal() { _window.close(); }
            int getFps() { return _fpsCounter.getFps(); }
            
            ShaderManager& getShaderManager() { return _shaderManager; }
            EventManager& getEventManager() { return _eventManager; }
            ComponentManager& getComponentManager() { return _componentManager; }
            ObjectManager& getObjectManager() { return _objectManager; }
            TextureManager& getTextureManager() { return _textureManager; }
            MaterialManager& getMaterialManager() { return _materialManager; }
            KeybindingManager& getKeybindingManager() { return _keybindingManager; }
            AnimationManager& getAnimationManager() { return _animationManager; }
            OverlayManager& getOverlayManager() { return _overlayManager; }
            
            Gui& getGuiManager() { return _gui; }
            AppWindow& getAppWindow() { return _window; }
            Camera& getMainCamera() { return _window.getCamera(); }
            Terrain& getTerrain() { return _terrain; }
            Scene* getTerrainRenderer() { return _window.getTerrain(); }
            void setGame(BaseGame* game);

            ~Engine();
            static Engine& getInstance();
    };
} // namespace LIA
#endif