#include <SDL3/SDL.h>
#include <string>
#include <cmath>

#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_sdl3.h"
#include "imgui/backends/imgui_impl_sdlrenderer3.h"

#include "LightSequencer.h"

enum class AppPage { Welcome, Sequencer, Settings };
enum class CreateMode { None, AddingLight };

// ========== FONCTIONS HELPER ==========

bool CircleButton(const char* id, ImVec2 center, float radius, ImU32 color, bool* hovered = nullptr)
{
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImGui::SetCursorScreenPos(ImVec2(center.x - radius, center.y - radius));
    ImGui::InvisibleButton(id, ImVec2(radius * 2, radius * 2));

    bool clicked = ImGui::IsItemClicked();
    bool isHovered = ImGui::IsItemHovered();
    if (hovered) *hovered = isHovered;
    
    drawList->AddCircleFilled(center, isHovered ? radius + 2 : radius, color);
    return clicked;
}

// Dessiner un bouton de couleur
bool ColorButton(const char* label, float r, float g, float b, ImVec2 size)
{
    ImVec4 c(r, g, b, 1.0f);
    ImGui::PushStyleColor(ImGuiCol_Button, c);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(
        std::min(c.x * 1.3f, 1.0f),
        std::min(c.y * 1.3f, 1.0f),
        std::min(c.z * 1.3f, 1.0f),
        1.0f
    ));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(2);
    return clicked;
}

// Palette de couleurs rapides
void DrawQuickColorPalette(LightSequencer& seq, int selectedStep)
{
    struct { const char* n; float r, g, b; } colors[] = {
        {"R", 1.0f, 0.0f, 0.0f}, {"V", 0.0f, 1.0f, 0.0f},
        {"B", 0.0f, 0.0f, 1.0f}, {"J", 1.0f, 1.0f, 0.0f},
        {"O", 1.0f, 0.5f, 0.0f}, {"M", 1.0f, 0.0f, 1.0f}
    };
    
    for (int i = 0; i < 6; ++i) {
        ImGui::PushID(i);
        if (ColorButton(colors[i].n, colors[i].r, colors[i].g, colors[i].b, ImVec2(35, 30)))
            seq.setStepColor(selectedStep, colors[i].r, colors[i].g, colors[i].b);
        ImGui::PopID();
        if ((i + 1) % 2 != 0) ImGui::SameLine();
    }
}

// Dessiner une lumière
void DrawLight(LightSequencer& seq, int i, ImVec2 canvasPos, float bgTime, int selectedStep, CreateMode createMode)
{
    auto pos = seq.getStepPosition(i);
    auto color = seq.getStepColor(i);
    float intensity = seq.getStepIntensity(i);
    float size = seq.getStepSize(i);
    
    ImVec2 center(canvasPos.x + pos[0], canvasPos.y + pos[1]);
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    
    // Calculer la couleur
    ImU32 circleColor;
    if (seq.isStepActive(i)) {
        float mult = (i == seq.getCurrentStep() && seq.isRunning()) ? 
                     (0.7f + 0.3f * std::sin(bgTime * 8.0f)) : 1.0f;
        circleColor = IM_COL32(
            (int)(color[0] * 255 * intensity * mult),
            (int)(color[1] * 255 * intensity * mult),
            (int)(color[2] * 255 * intensity * mult),
            255
        );
    } else {
        circleColor = IM_COL32(70, 70, 70, 255);
    }
    
    // Halo si sélectionné
    if (i == selectedStep)
        drawList->AddCircle(center, size + 6, IM_COL32(255, 220, 0, 255), 0, 3.0f);
    
    // Bouton
    bool hovered = false;
    CircleButton(("light" + std::to_string(i)).c_str(), center, size, circleColor, &hovered);
    
    if (hovered)
        drawList->AddCircle(center, size + 2, IM_COL32(255, 255, 255, 100), 0, 1.0f);
    
    // Numéro
    if (i == selectedStep || hovered) {
        char label[16];
        snprintf(label, sizeof(label), "#%d", i + 1);
        ImVec2 textSize = ImGui::CalcTextSize(label);
        
        drawList->AddRectFilled(
            ImVec2(center.x - textSize.x / 2 - 3, center.y - size - 25),
            ImVec2(center.x + textSize.x / 2 + 3, center.y - size - 10),
            IM_COL32(0, 0, 0, 180), 3.0f
        );
        drawList->AddText(
            ImVec2(center.x - textSize.x / 2, center.y - size - 23),
            IM_COL32(255, 255, 255, 255), label
        );
    }
}

// ========== MAIN ==========

int main(int, char**)
{
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Light Sequencer - Projet 45", 1200, 700, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

    LightSequencer sequencer(0);
    AppPage currentPage = AppPage::Welcome;
    CreateMode createMode = CreateMode::None;
    int selectedStep = -1;
    
    bool appRunning = true;
    Uint64 lastTime = SDL_GetTicks();
    float bgTime = 0.0f;

    while (appRunning)
    {
        // Events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            if (event.type == SDL_EVENT_QUIT) appRunning = false;
        }

        // Delta time
        Uint64 now = SDL_GetTicks();
        float deltaTime = (now - lastTime) / 1000.0f;
        lastTime = now;
        sequencer.update(deltaTime);

        // Background
        bgTime += deltaTime;
        SDL_SetRenderDrawColor(renderer, 
            30 + 15 * sin(bgTime * 0.6f),
            15 + 10 * sin(bgTime * 0.9f),
            40 + 20 * sin(bgTime * 0.4f), 255);
        SDL_RenderClear(renderer);

        // ImGui frame
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // ========== PAGE WELCOME ==========
        if (currentPage == AppPage::Welcome)
        {
            ImGui::SetNextWindowPos(ImVec2(300, 150), ImGuiCond_FirstUseEver);
            ImGui::SetNextWindowSize(ImVec2(600, 400), ImGuiCond_FirstUseEver);
            ImGui::Begin("Accueil", nullptr, ImGuiWindowFlags_NoCollapse);

            ImGui::Spacing();
            ImGui::Text("Bienvenue dans mon application");
            ImGui::Separator();
            ImGui::Spacing(); ImGui::Spacing();

            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "SEQUENCEUR DE LUMIERE");
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Projet 45 - Comme pour Noel");
            ImGui::Spacing();
            ImGui::Text("Creez des sequences lumineuses dynamiques !");
            ImGui::Spacing(); ImGui::Spacing(); ImGui::Spacing();

            if (ImGui::Button("Commencer l'experience", ImVec2(400, 60)))
                currentPage = AppPage::Sequencer;

            ImGui::End();
        }

        // ========== PAGE SEQUENCER ==========
        if (currentPage == AppPage::Sequencer)
        {
            ImGui::Begin("Light Sequencer", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_MenuBar);

            // Menu
            if (ImGui::BeginMenuBar()) {
                if (ImGui::BeginMenu("Navigation")) {
                    if (ImGui::MenuItem("Accueil")) currentPage = AppPage::Welcome;
                    if (ImGui::MenuItem("Sequenceur")) currentPage = AppPage::Sequencer;
                    if (ImGui::MenuItem("Parametres")) currentPage = AppPage::Settings;
                    ImGui::EndMenu();
                }
                ImGui::EndMenuBar();
            }

            ImGui::Columns(2, nullptr, true);
            ImGui::SetColumnWidth(0, 250);
            
            // === PANNEAU GAUCHE ===
            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "CONTROLES");
            ImGui::Separator();
            ImGui::Spacing();

            // Démarrer/Arrêter
            if (ImGui::Button(sequencer.isRunning() ? "ARRETER" : "DEMARRER", ImVec2(-1, 50)))
                sequencer.toggleRunning();
            
            ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

            // BPM
            ImGui::Text("Rythme Global (BPM)");
            float bpm = sequencer.getBPM();
            if (ImGui::SliderFloat("##BPM", &bpm, 30.0f, 300.0f, "%.0f BPM"))
                sequencer.setBPM(bpm);

            ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

            // Création
            ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "CREATION");
            ImGui::Spacing();
            
            if (createMode == CreateMode::AddingLight) {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 0.6f, 0.0f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.7f, 0.2f, 1.0f));
                if (ImGui::Button("Mode Ajout : ON", ImVec2(-1, 50)))
                    createMode = CreateMode::None;
                ImGui::PopStyleColor(2);
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Cliquez dans la zone\npour ajouter ->");
            } else {
                if (ImGui::Button("Mode Ajout : OFF", ImVec2(-1, 50)))
                    createMode = CreateMode::AddingLight;
            }
            
            ImGui::Spacing();
            if (ImGui::Button("Retirer selection", ImVec2(-1, 35)) && selectedStep >= 0) {
                sequencer.removeLight(selectedStep);
                selectedStep = -1;
            }

            ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

            // Info lumière
            if (selectedStep >= 0 && selectedStep < sequencer.getLightCount()) {
                ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "LUMIERE #%d", selectedStep + 1);
                ImGui::Separator();
                ImGui::Spacing();
                
                bool active = sequencer.isStepActive(selectedStep);
                if (ImGui::Checkbox("Active", &active))
                    sequencer.toggleStep(selectedStep);
                
                ImGui::Spacing(); ImGui::Spacing();
                ImGui::Text("Couleur rapide :");
                ImGui::Spacing();
                
                DrawQuickColorPalette(sequencer, selectedStep);
                
                ImGui::Spacing(); ImGui::Spacing();
                ImGui::Text("Personnalisee :");
                auto color = sequencer.getStepColor(selectedStep);
                float colorArray[3] = {color[0], color[1], color[2]};
                if (ImGui::ColorEdit3("##C", colorArray, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
                    sequencer.setStepColor(selectedStep, colorArray[0], colorArray[1], colorArray[2]);
                
            } else {
                ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Aucune lumiere\nselectionnee");
            }

            ImGui::NextColumn();

            // === ZONE DE CREATION ===
            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "ZONE DE CREATION");
            ImGui::Separator();
            ImGui::Spacing();

            ImVec2 canvasPos = ImGui::GetCursorScreenPos();
            ImVec2 canvasSize = ImGui::GetContentRegionAvail();
            canvasSize.y = std::max(canvasSize.y, 500.0f);

            ImDrawList* drawList = ImGui::GetWindowDrawList();
            drawList->AddRectFilled(canvasPos, 
                ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y),
                IM_COL32(30, 30, 40, 255));
            drawList->AddRect(canvasPos, 
                ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y),
                IM_COL32(100, 100, 120, 255), 0.0f, 0, 2.0f);

            ImGui::SetCursorScreenPos(canvasPos);
            ImGui::InvisibleButton("canvas", canvasSize);
            
            bool canvasHovered = ImGui::IsItemHovered();
            bool canvasClicked = ImGui::IsItemClicked();

            // Ajout de lumière
            if (createMode == CreateMode::AddingLight && canvasClicked) {
                ImVec2 mousePos = ImGui::GetMousePos();
                float x = mousePos.x - canvasPos.x;
                float y = mousePos.y - canvasPos.y;
                if (x >= 20 && x <= canvasSize.x - 20 && y >= 20 && y <= canvasSize.y - 20) {
                    sequencer.addLight(x, y);
                    selectedStep = sequencer.getLightCount() - 1;
                }
            }

            // Affichage des lumières
            for (int i = 0; i < sequencer.getLightCount(); ++i) {
                DrawLight(sequencer, i, canvasPos, bgTime, selectedStep, createMode);
                
                // Gestion du clic
                if (ImGui::IsItemClicked() && createMode == CreateMode::None)
                    selectedStep = i;
            }

            // Message si vide
            if (sequencer.getLightCount() == 0) {
                const char* msg = "Activez le mode ajout et cliquez pour creer des lumieres";
                ImVec2 textSize = ImGui::CalcTextSize(msg);
                drawList->AddText(
                    ImVec2(canvasPos.x + (canvasSize.x - textSize.x) / 2,
                           canvasPos.y + (canvasSize.y - textSize.y) / 2),
                    IM_COL32(120, 120, 120, 255), msg);
            }

            // Curseur en mode création
            if (canvasHovered && createMode == CreateMode::AddingLight) {
                ImVec2 mousePos = ImGui::GetMousePos();
                drawList->AddCircle(mousePos, 20.0f, IM_COL32(100, 255, 100, 200), 0, 2.0f);
                drawList->AddLine(ImVec2(mousePos.x - 10, mousePos.y), 
                                ImVec2(mousePos.x + 10, mousePos.y),
                                IM_COL32(100, 255, 100, 255), 2.0f);
                drawList->AddLine(ImVec2(mousePos.x, mousePos.y - 10), 
                                ImVec2(mousePos.x, mousePos.y + 10),
                                IM_COL32(100, 255, 100, 255), 2.0f);
            }

            ImGui::Columns(1);
            ImGui::End();
        }

        // ========== PAGE SETTINGS ==========
        if (currentPage == AppPage::Settings)
        {
            ImGui::SetNextWindowSize(ImVec2(1000, 700), ImGuiCond_FirstUseEver);
            ImGui::Begin("Parametres", nullptr, ImGuiWindowFlags_NoCollapse);
            
            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "PARAMETRES AVANCES");
            ImGui::Separator();
            ImGui::Spacing();
            
            if (ImGui::Button("< Retour au Sequenceur", ImVec2(250, 40)))
                currentPage = AppPage::Sequencer;
            
            ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

            if (selectedStep >= 0 && selectedStep < sequencer.getLightCount()) {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 1.0f, 0.5f, 1.0f));
                ImGui::Text("EDITION COMPLETE - LUMIERE #%d", selectedStep + 1);
                ImGui::PopStyleColor();
                ImGui::Separator();
                ImGui::Spacing();
                
                ImGui::Columns(2, nullptr, false);
                ImGui::SetColumnWidth(0, 450);
                
                // Colonne 1
                ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.5f, 1.0f), "PROPRIETES DE BASE");
                ImGui::Separator();
                ImGui::Spacing();
                
                bool active = sequencer.isStepActive(selectedStep);
                if (ImGui::Checkbox("Lumiere active", &active))
                    sequencer.toggleStep(selectedStep);
                
                ImGui::Spacing(); ImGui::Spacing();
                
                // Couleurs prédéfinies
                struct { const char* n; float r, g, b; } presets[] = {
                    {"Rouge", 1.0f, 0.0f, 0.0f}, {"Vert", 0.0f, 1.0f, 0.0f},
                    {"Bleu", 0.0f, 0.0f, 1.0f}, {"Jaune", 1.0f, 1.0f, 0.0f},
                    {"Orange", 1.0f, 0.5f, 0.0f}, {"Violet", 0.5f, 0.0f, 1.0f},
                    {"Rose", 1.0f, 0.0f, 0.5f}, {"Cyan", 0.0f, 1.0f, 1.0f},
                    {"Blanc", 1.0f, 1.0f, 1.0f}, {"Magenta", 1.0f, 0.0f, 1.0f}
                };
                
                ImGui::Text("Couleurs predefinies");
                ImGui::Spacing();
                for (int i = 0; i < 10; ++i) {
                    ImGui::PushID(i);
                    if (ColorButton(presets[i].n, presets[i].r, presets[i].g, presets[i].b, ImVec2(80, 30)))
                        sequencer.setStepColor(selectedStep, presets[i].r, presets[i].g, presets[i].b);
                    ImGui::PopID();
                    if ((i + 1) % 5 != 0) ImGui::SameLine();
                }
                
                ImGui::Spacing(); ImGui::Spacing();
                
                ImGui::Text("Couleur personnalisee");
                auto color = sequencer.getStepColor(selectedStep);
                float colorArray[3] = {color[0], color[1], color[2]};
                if (ImGui::ColorEdit3("##Couleur", colorArray, ImGuiColorEditFlags_PickerHueWheel | ImGuiColorEditFlags_DisplayRGB))
                    sequencer.setStepColor(selectedStep, colorArray[0], colorArray[1], colorArray[2]);
                
                ImGui::Spacing(); ImGui::Spacing();
                
                ImGui::Text("Intensite lumineuse");
                float intensity = sequencer.getStepIntensity(selectedStep);
                if (ImGui::SliderFloat("##Intensite", &intensity, 0.0f, 1.0f, "%.2f"))
                    sequencer.setStepIntensity(selectedStep, intensity);
                
                ImGui::Spacing();
                
                ImGui::Text("Taille de la lumiere");
                float size = sequencer.getStepSize(selectedStep);
                if (ImGui::SliderFloat("##Taille", &size, 10.0f, 50.0f, "%.0f px"))
                    sequencer.setStepSize(selectedStep, size);
                
                ImGui::NextColumn();
                
                // Colonne 2
                ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.5f, 1.0f), "ANIMATION & RYTHME");
                ImGui::Separator();
                ImGui::Spacing();
                
                ImGui::Text("Multiplicateur de vitesse");
                float speed = sequencer.getStepSpeed(selectedStep);
                if (ImGui::SliderFloat("##Vitesse", &speed, 0.1f, 5.0f, "x%.1f"))
                    sequencer.setStepSpeed(selectedStep, speed);
                
                ImGui::Spacing();
                ImGui::TextWrapped("Controle la vitesse de cette lumiere.");
                ImGui::Spacing(); ImGui::Spacing();
                
                ImGui::Text("Animation couleur");
                bool colorAnim = sequencer.getStepColorAnimation(selectedStep);
                if (ImGui::Checkbox("Activer l'animation", &colorAnim))
                    sequencer.setStepColorAnimation(selectedStep, colorAnim);
                
                ImGui::Spacing();
                
                if (colorAnim) {
                    ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.3f, 1.0f), "Mode actif");
                    ImGui::Spacing();
                    ImGui::Text("Couleur cible");
                    float targetColor[3] = {colorArray[0], colorArray[1], colorArray[2]};
                    if (ImGui::ColorEdit3("##CouleurCible", targetColor, ImGuiColorEditFlags_PickerHueWheel))
                        sequencer.setStepTargetColor(selectedStep, targetColor[0], targetColor[1], targetColor[2]);
                } else {
                    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Animation desactivee.");
                }
                
                ImGui::Columns(1);
                ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
                
                // Actions
                if (ImGui::Button("Reinitialiser", ImVec2(280, 40))) {
                    sequencer.setStepColor(selectedStep, 1.0f, 1.0f, 1.0f);
                    sequencer.setStepIntensity(selectedStep, 1.0f);
                    sequencer.setStepSize(selectedStep, 20.0f);
                    sequencer.setStepSpeed(selectedStep, 1.0f);
                    sequencer.setStepColorAnimation(selectedStep, false);
                }
                
                ImGui::SameLine();
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
                if (ImGui::Button("Supprimer", ImVec2(280, 40))) {
                    sequencer.removeLight(selectedStep);
                    selectedStep = -1;
                }
                ImGui::PopStyleColor();
                
            } else {
                ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), 
                    "Aucune lumiere selectionnee.\nSelectionnez une lumiere dans le sequenceur.");
            }
            
            ImGui::End();
        }

        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}