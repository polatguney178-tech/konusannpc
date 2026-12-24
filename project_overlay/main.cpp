#include <mod/amlmod.h>
#include <mod/logger.h>
#include <plugin-sdk/game_sa/Events.h>
#include <plugin-sdk/renderware/imgui/imgui_impl_renderware.h>
#include "src/gui.h"

MYMOD(livingcity.ai, LivingCityAI, 0.1, OpenAI)

ON_MOD_LOAD() {
    logger->SetTag("Living City AI");
    logger->Info("Living City AI loading...");
    ImGui_ImplRenderWare_Init(Gui::Draw);
    Events::shutdownRwEvent += Gui::Shutdown;
    logger->Info("Living City AI UI initialized (prototype).");
}
