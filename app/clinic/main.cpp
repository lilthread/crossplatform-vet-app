#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_stdinc.h>
#include <clinic/database/database.hpp>
#include <clinic/ui/app.hpp>
#include <mutex>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <cstddef>
#include "../../assets/fonts/inter_font.hpp"

namespace
{
  auto databasePath() -> std::filesystem::path
  {
#if defined(__EMSCRIPTEN__)
    return "/data/vetdatabase.db";
#elif defined(__ANDROID__)
    char* pref = ::SDL_GetPrefPath("vet", "clinic");
    if (!pref)
      return {};
    std::string path = std::string{pref} + "vetdatabase.db";
    ::SDL_free(pref);
    return path;
#else
    return "vetdatabase.db";
#endif
  }
  SDL_Window* window{};
  SDL_Renderer* renderer{};
  Vet::Database* database{};
  Vet::UI::App* ui{};

  bool quit_requested = false;
  Uint64 redraw_until = 0;
  constexpr Uint64 redraw_grace_ms = 500;
  bool window_shown = false;

  inline auto requestRedraw() -> void
  {
    redraw_until = ::SDL_GetTicks() + redraw_grace_ms;
  }

  inline auto theme() -> void
  {
    ImGui::StyleColorsDark();
    auto& s = ImGui::GetStyle();
    auto& c = s.Colors;

    s.WindowPadding = {20, 18};
    s.FramePadding = {12, 9};
    s.ItemSpacing = {10, 12};
    s.ItemInnerSpacing = {8, 6};
    s.CellPadding = {10, 8};
    s.ScrollbarSize = 11.0F;
    s.GrabMinSize = 10.0F;
    s.WindowRounding = 10.0F;
    s.ChildRounding = 8.0F;
    s.FrameRounding = 6.0F;
    s.PopupRounding = 0.0F;
    s.ScrollbarRounding = 8.0F;
    s.GrabRounding = 6.0F;
    s.TabRounding = 6.0F;
    // Subtle borders
    s.WindowBorderSize = 1.0F;
    s.ChildBorderSize = 1.0F;
    s.FrameBorderSize = 0.0F;
    s.PopupBorderSize = 1.0F;
    s.TabBorderSize = 0.0F;

    c[ImGuiCol_WindowBg] = {.055F, .075F, .085F, 1};
    c[ImGuiCol_ChildBg] = {.075F, .095F, .105F, 1};
    c[ImGuiCol_Button] = {.12F, .38F, .32F, 1};
    c[ImGuiCol_ButtonHovered] = {.16F, .48F, .39F, 1};
    c[ImGuiCol_ButtonActive] = {.10F, .31F, .27F, 1};
    c[ImGuiCol_Header] = {.12F, .34F, .29F, 1};
  }
}

auto SDL_AppInit(void**, int, char**) -> ::SDL_AppResult
{
  if (!::SDL_Init(SDL_INIT_VIDEO))
  {
    ::SDL_Log("SDL_Init failed: %s", ::SDL_GetError());
    return ::SDL_APP_FAILURE;
  }

  if (!::SDL_CreateWindowAndRenderer(
        "Veterinary Clinic", 1280, 800, SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_RESIZABLE, &window, &renderer))
  {
    ::SDL_Log("CreateWindowAndRenderer failed: %s", ::SDL_GetError());
    return ::SDL_APP_FAILURE;  // throw std::runtime_error(::SDL_GetError());
  }

#ifdef __EMSCRIPTEN__
  ::SDL_SetWindowFillDocument(window, true);
#endif

  ::SDL_SetRenderVSync(renderer, 1);

  ::IMGUI_CHECKVERSION();
  ::ImGui::CreateContext();

  ::ImGuiIO& io = ::ImGui::GetIO();
  io.IniFilename = nullptr;  // skip imgui.ini file IO

  theme();
  // Font
  ::ImFontConfig config{};
  config.FontDataOwnedByAtlas = false;

  io.FontDefault = io.Fonts->AddFontFromMemoryTTF(
    const_cast<unsigned char*>(inter_font), static_cast<int>(inter_font_len), 18.0F, &config);

  if (!io.FontDefault)
  {
    ::SDL_Log("Failed to load Inter font");
    return ::SDL_APP_FAILURE;
  }

  if (!::ImGui_ImplSDL3_InitForSDLRenderer(window, renderer))
  {
    ::SDL_Log("Failed to initialize ImGui SDL3 backend");
    return ::SDL_APP_FAILURE;
  }

  if (!::ImGui_ImplSDLRenderer3_Init(renderer))
  {
    ::SDL_Log("Failed to initialize ImGui SDL renderer backend");
    return ::SDL_APP_FAILURE;
  }

  const Uint64 t0 = ::SDL_GetPerformanceCounter();

  database = new Vet::Database{databasePath()}; 
  database->initialize();
  ui = new Vet::UI::App {*database};
#ifndef NDEBUG
  ::SDL_Log("db init: %.1f ms",
            static_cast<double>(::SDL_GetPerformanceCounter() - t0) * 1000.0
              / static_cast<double>(::SDL_GetPerformanceFrequency()));
#else
  (void)t0;
#endif


  requestRedraw();
  return ::SDL_APP_CONTINUE;
}

auto SDL_AppEvent(void*, ::SDL_Event* event) -> ::SDL_AppResult
{
  ::ImGui_ImplSDL3_ProcessEvent(event);
  if (event->type == ::SDL_EVENT_QUIT)
  {
#if defined(__ANDROID__) || defined(__EMSCRIPTEN__)
    return ::SDL_APP_SUCCESS;
#else
    quit_requested = true;
#endif
  }
  if (event->key.key == SDLK_ESCAPE)
    return ::SDL_APP_SUCCESS;
  requestRedraw();
  return ::SDL_APP_CONTINUE;
}

auto SDL_AppIterate(void*) -> ::SDL_AppResult
{
  auto const& io = ::ImGui::GetIO();
  bool const busy = ::SDL_GetTicks() < redraw_until || io.WantTextInput  // caret blinks
                    || ::ImGui::IsAnyItemActive() || quit_requested;

  if (!busy)
  {
    ::SDL_Delay(16);
    return ::SDL_APP_CONTINUE;
  }
  ::ImGui_ImplSDLRenderer3_NewFrame();
  ::ImGui_ImplSDL3_NewFrame();
  ::ImGui::NewFrame();

  ::ImGui::SetNextWindowPos({0, 0});
  ::ImGui::SetNextWindowSize(io.DisplaySize);

  ui->render();

  ::ImGui::Render();
  ::SDL_SetRenderDrawColor(renderer, 14, 19, 22, 255);
  ::SDL_RenderClear(renderer);
  ::SDL_SetRenderScale(renderer, io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
  ::ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);

  ::SDL_RenderPresent(renderer);

  if (!window_shown)
  {
    ::SDL_ShowWindow(window);
    window_shown = true;
  }

  return ::SDL_APP_CONTINUE;
}

auto SDL_AppQuit(void*, ::SDL_AppResult) -> void
{
  delete database;
  delete ui;
  database = nullptr;
  ui = nullptr;
  ::ImGui_ImplSDLRenderer3_Shutdown();
  ::ImGui_ImplSDL3_Shutdown();
  ::ImGui::DestroyContext();
}
