
#include "gui.h"
#include <plugin-sdk/game_sa/engine/RsGlobal.h>
#include <plugin-sdk/renderware/imgui/imgui_impl_renderware.h>
#include <algorithm>
#include <cstring>
#include <string>

namespace {
bool g_open = true;
int g_profile = 0;
char g_message[501] = {};
std::string g_lastReply =
    "Prototype UI is loaded. Connect a private AI backend to enable live replies.";

const char* kProfiles[] = {
    "Nearby civilian", "Denise", "Sweet", "Ryder", "Big Smoke",
    "Grove Street member", "Ballas member", "Club worker"
};

void DrawLauncher(float scale) {
    ImGui::SetNextWindowPos(
        ImVec2(RsGlobal.maximumWidth - 150.0f * scale, 24.0f * scale));
    ImGui::SetNextWindowSize(ImVec2(126.0f * scale, 48.0f * scale));
    if (ImGui::Begin("##LivingCityLauncher", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoMove)) {
        if (ImGui::Button(g_open ? "HIDE CHAT" : "TALK", ImVec2(-1, -1)))
            g_open = !g_open;
    }
    ImGui::End();
}

void DrawChat(float scale) {
    ImGui::SetNextWindowPos(
        ImVec2(RsGlobal.maximumWidth * 0.5f, RsGlobal.maximumHeight * 0.48f),
        ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(470.0f * scale, 340.0f * scale),
                             ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Living City AI - English NPC Chat", &g_open,
                     ImGuiWindowFlags_NoCollapse)) {
        ImGui::TextWrapped("English dialogue prototype");
        ImGui::Separator();
        ImGui::Combo("Character profile", &g_profile, kProfiles,
                     IM_ARRAYSIZE(kProfiles));
        ImGui::Spacing();
        ImGui::TextWrapped("NPC reply:");
        ImGui::BeginChild("##Reply", ImVec2(0, 92.0f * scale), true);
        ImGui::TextWrapped("%s", g_lastReply.c_str());
        ImGui::EndChild();
        ImGui::Spacing();
        ImGui::Text("Your message (max 500 characters):");
        ImGui::InputTextMultiline("##Message", g_message, sizeof(g_message),
                                  ImVec2(-1, 72.0f * scale));
        if (ImGui::Button("Send", ImVec2(130.0f * scale, 38.0f * scale))) {
            if (g_message[0] != '\0') {
                g_lastReply =
                    "No AI server is connected yet. Your message was not sent. "
                    "The online backend must be configured before live NPC replies work.";
                g_message[0] = '\0';
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Clear", ImVec2(110.0f * scale, 38.0f * scale))) {
            g_message[0] = '\0';
        }
        ImGui::Separator();
        ImGui::TextWrapped(
            "Build check: AML UI prototype only. Nearby-ped detection, "
            "story-character identification, relationship actions and online AI "
            "are not implemented in this starter.");
    }
    ImGui::End();
}
}

namespace Gui {
void Draw() {
    const float scale = std::clamp(
        static_cast<float>(RsGlobal.maximumHeight) / 720.0f, 0.8f, 2.0f);
    DrawLauncher(scale);
    if (g_open)
        DrawChat(scale);
}
void Shutdown() {}
}
