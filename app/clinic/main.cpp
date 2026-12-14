// TODO
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_timer.h>
#include <cstddef>
#include "utils.hpp"
#include "database/database.hpp"
#include <imgui.h>
#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>

constexpr char const* TITLE  = "Hello World";
constexpr std::size_t WINDOW_WIDTH  = 1200;
constexpr std::size_t WINDOW_HEIGHT = 800;

inline SDL_Window* window  {};
inline SDL_Renderer* render{};

constexpr auto load() noexcept -> void
{
}

auto update(::SDL_Event* event) -> ::SDL_AppResult
{
  if (event->type == ::SDL_EVENT_QUIT)
  {
    return ::SDL_APP_SUCCESS;
  } else if (is_key_pressed(SDLK_Q, event))
  {
    return ::SDL_APP_SUCCESS;
  }
  return ::SDL_APP_CONTINUE;
}

auto draw() -> void
{
  ::SDL_SetRenderDrawColor(render, 0, 0, 0, SDL_ALPHA_OPAQUE);
  ::SDL_RenderClear(render);
  ::SDL_RenderPresent(render);
}

auto SDL_AppEvent(void*, ::SDL_Event* event) -> ::SDL_AppResult { return update(event); }
auto SDL_AppIterate(void*) -> SDL_AppResult { draw(); return SDL_APP_CONTINUE; }

auto SDL_AppInit(void**, int, char**) -> ::SDL_AppResult
{
  if (!::SDL_Init(SDL_INIT_VIDEO))
  {
    ::SDL_Log("Couldn't initialize SDL: %s", ::SDL_GetError());
    return ::SDL_APP_FAILURE;
  }

  if (!::SDL_CreateWindowAndRenderer(TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &render))
  {
    ::SDL_Log("Couldn't create window/render: %s", ::SDL_GetError());
    return ::SDL_APP_FAILURE;
  }
  ::SDL_SetRenderLogicalPresentation(render, WINDOW_WIDTH, WINDOW_HEIGHT, ::SDL_LOGICAL_PRESENTATION_LETTERBOX);

  load();

  return ::SDL_APP_CONTINUE;
}


/* This function runs once at shutdown. */
/* SDL will clean up the window/renderer for us. */
void SDL_AppQuit(void*, SDL_AppResult) {}

