#include "UIManager.h"
#include "Objects/Drawable/LogoObject.h"
#include "Objects/Drawable/TextObject.h"

#include <imgui.h>
#include <imgui-SFML.h>

UIManager::UIManager(
    const std::vector<std::string>& logoNames,
    UIState& state,
    LogoObject& logo,
    TextObject& pauseText
    ):
m_logoNames(logoNames),
m_state(state),
m_logo(logo),
m_pauseText(pauseText)
{}

void UIManager::init(sf::RenderWindow& window) {
    ImGui::SFML::Init(window);
}

void UIManager::processEvent(sf::RenderWindow& window, const sf::Event& event) {
    ImGui::SFML::ProcessEvent(window, event);
}

void UIManager::update(sf::RenderWindow& window, sf::Time dt) {
    ImGui::SFML::Update(window, dt);
    buildUI();
}

void UIManager::draw(sf::RenderWindow& window) {
    ImGui::SFML::Render(window);
}

void UIManager::shutdown() {
    ImGui::SFML::Shutdown();
}

void UIManager::buildUI() {
    ImGui::SetNextWindowPos(ImVec2(10.f, 10.f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(300.f, 0.f), ImGuiCond_Always);
    ImGui::Begin("Settings", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);

    std::vector<const char*> items;
    items.reserve(m_logoNames.size());
    for (auto& n : m_logoNames) items.push_back(n.c_str());

    if (ImGui::Combo("Logo", &m_state.logoIndex,
                     items.data(), static_cast<int>(items.size()))) {
        m_logo.setLogoIndex(m_state.logoIndex);
    }

    if (ImGui::SliderFloat("Speed", &m_state.speed, 10.f, 1000.f, "%.1f px/s")) {
        m_logo.setSpeed(m_state.speed);
    }

    if (ImGui::SliderFloat("Scale", &m_state.scale, 0.1f, 5.f, "%.2f")) {
        m_logo.setScale(m_state.scale);
    }

    if (ImGui::ColorEdit3("Color", m_state.color.data())) {
        m_logo.setColor(m_state.color);
    }

    if (ImGui::Button("Reset position")) {
        m_logo.resetPosition();
    }

    ImGui::Separator();

    ImGui::Text("Pause text:");
    if (ImGui::InputText("##pausetext", m_state.pauseText,
                         sizeof(m_state.pauseText))) {
        m_pauseText.setText(m_state.pauseText);
    }

    ImGui::Separator();
    ImGui::TextDisabled("Space – toggle pause");

    ImGui::End();
}
