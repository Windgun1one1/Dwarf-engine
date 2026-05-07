#include "engine.h"  // public includes
#include "window.h"

Engine *Engine::instance = null;

Engine::Engine() {
    initialized = false;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        return;
    }
    _window = SDL_CreateWindow("Asciive", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    if (!_window) {
        SDL_Quit();
        return;
    }

    renderer = new Renderer(_window);
    initialized = true;
    quit = false;
}

Engine& Engine::GetEngine() {
    if (!instance) CreateEngine();
    return *instance;
}

bool Engine::CreateEngine() {
    if (instance) return false;
    instance = new Engine;
    return instance->initialized;
}

void Engine::DestroyEngine() {
    delete GetEngine().renderer;
    SDL_DestroyWindow(GetEngine()._window);
    SDL_Quit();
    delete instance;
}

bool Engine::loadTileset(const char* path) const {
    if (path == null) return false;
    SDL_Surface * surface = SDL_LoadBMP(path);
    if (!surface) return false;
    SDL_SetSurfaceColorKey(surface, true, 0xff00fe);
    if (!renderer->setTileset(surface)) {
        SDL_DestroySurface(surface);
        return false;
    }
    SDL_DestroySurface(surface);
    return true;

}

void Engine::declare_component(unsigned component_id, size_t component_size) {
    components[component_id].declare_size(component_size);
}

