#include <clinic/database/database.hpp>
#include <clinic/ui/app.hpp>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace
{
  SDL_Window* window{};
  SDL_Renderer* renderer{};
  Vet::Database* database{};
  Vet::UI::App* ui{};

  void theme()
  {
    ImGui::StyleColorsDark();
    auto& s = ImGui::GetStyle();
    s.WindowRounding = 8;
    s.ChildRounding = 8;
    s.FrameRounding = 5;
    s.WindowPadding = {18, 18};
    s.FramePadding = {11, 8};
    s.ItemSpacing = {10, 11};
    auto& c = s.Colors;
    c[ImGuiCol_WindowBg] = {.055F, .075F, .085F, 1};
    c[ImGuiCol_ChildBg] = {.075F, .095F, .105F, 1};
    c[ImGuiCol_Button] = {.12F, .38F, .32F, 1};
    c[ImGuiCol_ButtonHovered] = {.16F, .48F, .39F, 1};
    c[ImGuiCol_ButtonActive] = {.10F, .31F, .27F, 1};
    c[ImGuiCol_Header] = {.12F, .34F, .29F, 1};
  }
}

SDL_AppResult SDL_AppInit(void**, int, char**)
{
  try
  {
    if (!SDL_Init(SDL_INIT_VIDEO))
      throw std::runtime_error(SDL_GetError());
    if (!SDL_CreateWindowAndRenderer("Veterinary Clinic", 1280, 800, SDL_WINDOW_RESIZABLE, &window, &renderer))
      throw std::runtime_error(SDL_GetError());
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    theme();
    if (!ImGui_ImplSDL3_InitForSDLRenderer(window, renderer))
      throw std::runtime_error("ImGui SDL3 platform backend initialization failed");
    if (!ImGui_ImplSDLRenderer3_Init(renderer))
      throw std::runtime_error("ImGui SDL renderer backend initialization failed");

    database = new Vet::Database("vetdatabase.db");
    database->initialize();
    ui = new Vet::UI::App(*database);
    return ::SDL_APP_CONTINUE;
  }
  catch (const std::exception& e)
  {
    SDL_Log("Clinic startup error: %s", e.what());
    return ::SDL_APP_FAILURE;
  }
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
  const auto size = ::ImGui::GetIO().DisplaySize;
  ::ImGui::SetNextWindowPos({0, 0});
  ::ImGui::SetNextWindowSize(size);
  ui->render();
  ::ImGui::Render();
  ::SDL_SetRenderDrawColor(renderer, 14, 19, 22, 255);
  ::SDL_RenderClear(renderer);
  ::ImGui_ImplSDLRenderer3_RenderDrawData(::ImGui::GetDrawData(), renderer);
  ::SDL_RenderPresent(renderer);
  return ::SDL_APP_CONTINUE;
}

auto SDL_AppQuit(void*, ::SDL_AppResult) -> void 
{
  delete ui;
  ui = nullptr;
  delete database;
  database = nullptr;
  ::ImGui_ImplSDLRenderer3_Shutdown();
  ::ImGui_ImplSDL3_Shutdown();
  ::ImGui::DestroyContext();
}
