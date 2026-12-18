#include <SDL3/SDL_init.h>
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
  SDL_Window* window{};
  SDL_Renderer* renderer{};
  inline Vet::Database database{"vetdatabase.db"};
  inline Vet::UI::App ui{database};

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
  // try
  //{
  if (!::SDL_Init(SDL_INIT_VIDEO))
    return ::SDL_APP_FAILURE;  // throw std::runtime_error(::SDL_GetError());

  if (!::SDL_CreateWindowAndRenderer("Veterinary Clinic", 1280, 800, SDL_WINDOW_RESIZABLE, &window, &renderer))
    return ::SDL_APP_FAILURE;  // throw std::runtime_error(::SDL_GetError());

  // Create ImGui context
  ::IMGUI_CHECKVERSION();
  ::ImGui::CreateContext();

  // Apply theme
  theme();
  // Font
  ::ImGuiIO& io = ::ImGui::GetIO();

  ::ImFontConfig config{};
  config.FontDataOwnedByAtlas = false;

  io.FontDefault = io.Fonts->AddFontFromMemoryTTF(
    const_cast<unsigned char*>(inter_font), static_cast<int>(inter_font_len), 17.0F, &config);

  if (!io.FontDefault)
    return ::SDL_APP_FAILURE;
  // throw std::runtime_error("Failed to load Inter");

  // Initialize backends
  if (!::ImGui_ImplSDL3_InitForSDLRenderer(window, renderer))
    return ::SDL_APP_FAILURE;
  // throw std::runtime_error("Failed to initialize ImGui SDL3 backend");

  if (!::ImGui_ImplSDLRenderer3_Init(renderer))
    return ::SDL_APP_FAILURE;
  // throw std::runtime_error("Failed to initialize ImGui SDL renderer backend");

  // Initialize application
  database.initialize();
  return ::SDL_APP_CONTINUE;
}

auto SDL_AppEvent(void*, ::SDL_Event* event) -> ::SDL_AppResult
{
  ::ImGui_ImplSDL3_ProcessEvent(event);
  if (event->type == ::SDL_EVENT_QUIT)
    return ::SDL_APP_SUCCESS;
  if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_Q && !event->key.repeat
      && !::ImGui::GetIO().WantCaptureKeyboard)
    return ::SDL_APP_SUCCESS;
  return ::SDL_APP_CONTINUE;
}

auto SDL_AppIterate(void*) -> ::SDL_AppResult
{
  ::ImGui_ImplSDLRenderer3_NewFrame();
  ::ImGui_ImplSDL3_NewFrame();
  ::ImGui::NewFrame();
  ::ImGui::SetNextWindowPos({0, 0});
  ::ImGui::SetNextWindowSize(::ImGui::GetIO().DisplaySize);
  ui.render();
  ::ImGui::Render();
  ::SDL_SetRenderDrawColor(renderer, 14, 19, 22, 255);
  ::SDL_RenderClear(renderer);
  ::ImGui_ImplSDLRenderer3_RenderDrawData(::ImGui::GetDrawData(), renderer);
  ::SDL_RenderPresent(renderer);
  return ::SDL_APP_CONTINUE;
}

auto SDL_AppQuit(void*, ::SDL_AppResult) -> void
{
  ::ImGui_ImplSDLRenderer3_Shutdown();
  ::ImGui_ImplSDL3_Shutdown();
  ::ImGui::DestroyContext();
}
