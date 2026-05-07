#ifndef ENGINE_H
#define ENGINE_H
#include <array>
#include <list>
#include <map>
#include <queue>
#include <stack>
#include <string>
#include <vector>
#include <SDL3/SDL.h>
#include "defs.h"

#include "anonymous_map.h"

// engine main api
bool dwarf_init();
void dwarf_start();
void dwarf_exit();


// entities
typedef uint64_t signature_t;
// leading zeros function, required due to fast cpu mappings
#define component_id(x) (sizeof(signature_t) * 8) - __builtin_clz(x) - 1
// MAX_COMPONENTS is strictly related to size of entity signature
#define MAX_COMPONENTS (sizeof(signature_t) * 8)
// entity_t represents entity id
typedef int32_t entity_t;
// window_t represents window id
typedef uint32_t window_t;


// system struct
typedef struct {
    signature_t component_id;
    signature_t signature;
    bool enabled;
    void (*action)(entity_t, void*);
} system_t;

class Window;
class Renderer {
public:
    explicit Renderer(SDL_Window * window);
    ~Renderer();

    bool setTileset(SDL_Surface *tileset);
    SDL_Renderer * r;

    void drawASCII(uint8_t code, int x, int y, uint32_t color, uint32_t backcolor);
    void drawASCII(tile_data_t data, int x, int y);
    void drawASCII(tile_data_t data, point_t pos);
    void drawText(std::string const& text, int x, int y, DRAW_POSITION pos, uint32_t color, uint32_t backcolor);
    void drawBox(SDL_Rect box, uint32_t color, uint32_t backcolor);
private:

    //original surface
    SDL_Surface * _tileset;
    // texture used by gpu
    SDL_Texture * tileset;
    SDL_Window * window;

    SDL_FRect backgroundTile{};
};

class Engine {
public:
    // singleton
    static Engine& GetEngine();
    static bool CreateEngine();
    static void DestroyEngine();

    // config
    bool loadTileset(const char* path) const;
private:
    // construction
    Engine();
    ~Engine() = default;

    // instance
    static Engine *instance;

public:
    // basic data
    SDL_Window *_window;
    bool initialized = false;
    bool quit;

    // rendering
    Renderer *renderer;

    // entities
    std::vector<signature_t> e_signatures;
    std::array<anonymous_map<entity_t>, MAX_COMPONENTS> components;
    entity_t next_entity_id = 0;
    std::stack<entity_t> free_entity_ids;

    void declare_component(unsigned component_id, size_t component_size);

    // systems
    std::map<unsigned, system_t> systems;
    unsigned next_system_id;

    // ui
    std::list<Window> windows;
    int selected_button;
    int selected_window;

};

#endif //ENGINE_H
