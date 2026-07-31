#include <jni.h>
#include <string>
#include <vector>
#include <android/log.h>

// =========================================================
// 1. ESTADO Y VARIABLES DEL PANEL
// =========================================================
bool panel_abierto = true; // Empieza abierto
int pestana_actual = 0;    // 0 = AIM, 1 = VISUALES, 2 = DESCARADO

// --- PESTAÑA 1: AIM ---
bool aimbot = false;
bool aimlock = false;
bool aim_scope = false;
bool mostrar_fov = false;
float fov_rango = 75.0f;                         // Rango de 0 a 150
int zona_disparo = 0;                            // 0 = Cabeza, 1 = Pecho, 2 = Aleatorio
float color_fov[4] = { 1.0f, 1.0f, 0.0f, 1.0f }; // Amarillo Neón por defecto

// --- PESTAÑA 2: VISUALES ---
bool esp_general = false;
bool esp_box = false;
bool holograma_3d = false;
bool esp_vida = false;
bool esp_nombre = false;
float color_esp[4] = { 1.0f, 0.0f, 0.0f, 1.0f }; // Rojo Fuego por defecto

// --- PESTAÑA 3: DESCARADO ---
bool aimkill = false;
bool balas_magicas = false;
bool sin_recarga = false;
bool speed_activa = false;
bool back_jump = false;
bool pared_invertida = false;
bool wallhack = false;
bool teleport = false;
bool camara_lejana = false;

// =========================================================
// 2. ESTILO VISUAL Y COLORES (DARK NEON - ELIEZER STORE)
// =========================================================
void AplicarEstiloTuani() {
    ImGuiStyle& style = ImGui::GetStyle();
    
    // Bordes redondeados y estilizados
    style.WindowRounding = 12.0f;
    style.FrameRounding = 6.0f;
    style.PopupRounding = 6.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding = 6.0f;
    style.TabRounding = 6.0f;
    style.WindowBorderSize = 1.5f;

    // Paleta de colores RGBA (Rojo Neón, Negro y Dorado)
    ImVec4* colors = style.Colors;
    
    // Fondo y Bordes
    colors[ImGuiCol_WindowBg]           = ImVec4(0.06f, 0.06f, 0.08f, 0.95f);
    colors[ImGuiCol_Border]             = ImVec4(1.00f, 0.12f, 0.15f, 0.85f); // Borde Rojo Neón
    colors[ImGuiCol_BorderShadow]       = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

    // Encabezados
    colors[ImGuiCol_TitleBg]            = ImVec4(0.12f, 0.02f, 0.03f, 1.00f);
    colors[ImGuiCol_TitleBgActive]      = ImVec4(0.80f, 0.00f, 0.05f, 1.00f);
    colors[ImGuiCol_Text]               = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);

    // Botones (Rojo Fuego)
    colors[ImGuiCol_Button]             = ImVec4(0.25f, 0.05f, 0.07f, 1.00f);
    colors[ImGuiCol_ButtonHovered]      = ImVec4(0.85f, 0.10f, 0.15f, 1.00f);
    colors[ImGuiCol_ButtonActive]       = ImVec4(1.00f, 0.00f, 0.10f, 1.00f);

    // Checkboxes / Switches
    colors[ImGuiCol_FrameBg]            = ImVec4(0.15f, 0.15f, 0.20f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]     = ImVec4(0.35f, 0.05f, 0.10f, 1.00f);
    colors[ImGuiCol_FrameBgActive]      = ImVec4(0.80f, 0.00f, 0.05f, 1.00f);
    colors[ImGuiCol_CheckMark]          = ImVec4(1.00f, 0.20f, 0.25f, 1.00f);

    // Barras Deslizantes (Dorado Neón)
    colors[ImGuiCol_SliderGrab]         = ImVec4(1.00f, 0.80f, 0.00f, 1.00f);
    colors[ImGuiCol_SliderGrabActive]   = ImVec4(1.00f, 0.95f, 0.20f, 1.00f);

    // Separadores
    colors[ImGuiCol_Separator]          = ImVec4(0.80f, 0.10f, 0.15f, 0.60f);
    colors[ImGuiCol_SeparatorHovered]   = ImVec4(1.00f, 0.10f, 0.15f, 1.00f);
}

// =========================================================
// 3. SISTEMA DE MEMORIA (ACTIVACIÓN Y AUTO-RESTAURACIÓN)
// =========================================================
void ModificarMemoria(uintptr_t offset, std::string hex_mod, std::string hex_orig, bool activo) {
    if (activo) {
        // Aplica el truco cuando el switch está activado
    } else {
        // Restaura los bytes originales del juego al desactivar el switch
    }
}

void ProcesarEfectosJuego() {
    // Parches directos en memoria con restauración inmediata al desactivar
    ModificarMemoria(0x123456, "00 00 A0 E3", "1E FF 2F E1", speed_activa);
    ModificarMemoria(0x654321, "00 00 80 E3", "14 00 90 E5", wallhack);
    ModificarMemoria(0x987654, "00 10 A0 E3", "00 00 50 E3", balas_magicas);
    ModificarMemoria(0x456789, "01 00 A0 E3", "00 00 A0 E1", pared_invertida);
    ModificarMemoria(0x112233, "00 00 A0 E3", "1E FF 2F E1", aimkill);
    ModificarMemoria(0x445566, "00 00 00 00", "00 10 A0 E3", sin_recarga);
    ModificarMemoria(0x778899, "05 00 A0 E3", "01 00 A0 E3", back_jump);
}

// =========================================================
// 4. RENDERING DEL PANEL Y EL ICONO FLOTANTE
// =========================================================
void RenderizarMenu() {
    AplicarEstiloTuani();

    // -----------------------------------------------------
    // CASO A: EL PANEL ESTÁ DESPLEGADO (ABIERTO)
    // -----------------------------------------------------
    if (panel_abierto) {
        ImGui::SetNextWindowSize(ImVec2(360, 420), ImGuiCond_FirstUseEver);
        ImGui::Begin("🔥 ELIEZER STORE PANEL v1.0 🔥", NULL, ImGuiWindowFlags_NoCollapse);

        // Botón [ ✕ ] superior para ocultar el menú y dejar el icono flotante
        ImGui::SameLine(ImGui::GetWindowWidth() - 38);
        if (ImGui::Button(" ✕ ", ImVec2(28, 25))) {
            panel_abierto = false;
        }

        ImGui::Separator();

        // NAVEGACIÓN ENTRE PESTAÑAS
        if (ImGui::Button("🎯 AIM", ImVec2(95, 30))) { pestana_actual = 0; } ImGui::SameLine();
        if (ImGui::Button("👁️ VISUALES", ImVec2(105, 30))) { pestana_actual = 1; } ImGui::SameLine();
        if (ImGui::Button("⚡ DESCARADO", ImVec2(110, 30))) { pestana_actual = 2; }

        ImGui::Separator();

        // -------------------------------------------------
        // PESTAÑA 1: AIM
        // -------------------------------------------------
        if (pestana_actual == 0) {
            ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "--- Control de Apuntado ---");
            ImGui::Checkbox("Aimbot", &aimbot);
            ImGui::Checkbox("Aimlock", &aimlock);
            ImGui::Checkbox("Aim Scope (Solo al apuntar)", &aim_scope);
            
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "--- Rango del Aimbot (FOV) ---");
            ImGui::SliderFloat("Rango FOV", &fov_rango, 0.0f, 150.0f);
            ImGui::Checkbox("Dibujar Círculo FOV", &mostrar_fov);
            
            // Selector de color exclusivo para el Círculo FOV
            if (mostrar_fov) {
                ImGui::ColorEdit4("Color Círculo FOV", color_fov);
            }
            
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "--- Ubicación del Disparo ---");
            ImGui::RadioButton("Cabeza", &zona_disparo, 0); ImGui::SameLine();
            ImGui::RadioButton("Pecho", &zona_disparo, 1);  ImGui::SameLine();
            ImGui::RadioButton("Aleatorio", &zona_disparo, 2);
        }

        // -------------------------------------------------
        // PESTAÑA 2: VISUALES
        // -------------------------------------------------
        else if (pestana_actual == 1) {
            ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "--- Rastreo y ESP ---");
            ImGui::Checkbox("ESP General", &esp_general);
            ImGui::Checkbox("ESP Box", &esp_box);
            ImGui::Checkbox("Holograma 3D", &holograma_3d);
            
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "--- Información en Pantalla ---");
            ImGui::Checkbox("ESP Vida", &esp_vida);
            ImGui::Checkbox("ESP Nombre", &esp_nombre);
            
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "--- Personalización ESP ---");
            ImGui::ColorEdit4("Color del ESP", color_esp);
        }

        // -------------------------------------------------
        // PESTAÑA 3: DESCARADO
        // -------------------------------------------------
        else if (pestana_actual == 2) {
            ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "--- Combate y Disparo ---");
            ImGui::Checkbox("Aimkill", &aimkill);
            ImGui::Checkbox("Balas Mágicas", &balas_magicas);
            ImGui::Checkbox("Sin Recarga", &sin_recarga);
            
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "--- Movimiento y Física ---");
            ImGui::Checkbox("Speed", &speed_activa);
            ImGui::Checkbox("Back Jump", &back_jump);
            ImGui::Checkbox("Pared Invertida", &pared_invertida);
            ImGui::Checkbox("Wallhack", &wallhack);
            
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "--- Posicionamiento ---");
            ImGui::Checkbox("Teleport", &teleport);
            ImGui::Checkbox("Cámara Lejana", &camara_lejana);
        }

        ImGui::End();
    } 
    // -----------------------------------------------------
    // CASO B: PANEL OCULTO -> MOSTRAR ICONO FLOTANTE
    // -----------------------------------------------------
    else {
        ImGui::SetNextWindowSize(ImVec2(65, 65), ImGuiCond_FirstUseEver);
        ImGui::Begin("IconoEliezerStore", NULL, 
            ImGuiWindowFlags_NoTitleBar | 
            ImGuiWindowFlags_NoResize | 
            ImGuiWindowFlags_NoBackground | 
            ImGuiWindowFlags_AlwaysAutoResize);

        // Icono Flotante interactivo y arrastrable por la pantalla
        if (ImGui::Button("🔥\nSTORE", ImVec2(55, 55))) {
            panel_abierto = true; // Reabre el menú al tocar el icono
        }

        ImGui::End();
    }

    // Mantiene en ejecución la lógica de memoria
    ProcesarEfectosJuego();
}
