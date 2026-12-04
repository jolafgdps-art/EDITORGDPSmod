#include <Geode/Geode.hpp>
#include <Geode/modify/CCHttpClient.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "ServerConfig.hpp"

#include <cstddef>
#include <string>

using namespace geode::prelude;

namespace {
constexpr char kDatabasePrefix[] = "/database";
constexpr std::size_t kDatabasePrefixLength = sizeof(kDatabasePrefix) - 1;

bool isGDPSProfileActive() {
    return Mod::get()->getSavedValue<bool>(editor_gdps::kGDPSProfileActiveKey, false);
}

std::string redirectToEditorGDPS(const char* rawURL) {
    if (!isGDPSProfileActive() || !rawURL) return {};

    const std::string url(rawURL);
    const auto schemeEnd = url.find("://");
    if (schemeEnd == std::string::npos) return {};

    const auto authorityStart = schemeEnd + 3;
    const auto authorityEnd = url.find_first_of("/?#", authorityStart);
    const auto authority = url.substr(
        authorityStart,
        authorityEnd == std::string::npos ? std::string::npos : authorityEnd - authorityStart
    );

    if (authority != "www.boomlings.com" && authority != "boomlings.com") return {};
    if (authorityEnd == std::string::npos || url[authorityEnd] != '/') return {};

    const auto pathAndQuery = url.substr(authorityEnd);
    if (pathAndQuery.rfind(kDatabasePrefix, 0) != 0) return {};
    if (pathAndQuery.size() > kDatabasePrefixLength &&
        pathAndQuery[kDatabasePrefixLength] != '/' &&
        pathAndQuery[kDatabasePrefixLength] != '?' &&
        pathAndQuery[kDatabasePrefixLength] != '#') {
        return {};
    }

    std::string suffix = pathAndQuery.substr(kDatabasePrefixLength);
    std::string destination = editor_gdps::kGDPSBaseURL;
    if (!suffix.empty() && suffix.front() == '/') {
        suffix.erase(0, 1);
    }
    destination += suffix;
    return destination;
}
}

class $modify(CCHttpClient) {
    void send(CCHttpRequest* request) {
        if (request) {
            const auto redirected = redirectToEditorGDPS(request->getUrl());
            if (!redirected.empty()) {
                request->setUrl(redirected.c_str());
            }
        }
        CCHttpClient::send(request);
    }
};

class $modify(EditorGDPSMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto menu = this->getChildByID("bottom-menu");
        if (!menu || menu->getChildByID("editor-gdps-switch-button")) return true;

        auto label = CCLabelBMFont::create("S", "bigFont.fnt");
        if (!label) return true;
        label->setScale(0.7f);

        auto sprite = CircleButtonSprite::create(
            label,
            CircleBaseColor::Green,
            CircleBaseSize::MediumAlt
        );
        if (!sprite) return true;

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(EditorGDPSMenuLayer::onSwitchServers)
        );
        if (!button) return true;

        button->setID("editor-gdps-switch-button");
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void onSwitchServers(CCObject*) {
        const bool currentIsGDPS = isGDPSProfileActive();
        const auto currentName = currentIsGDPS ? "EDITOR GDPS" : "RobTop";

        geode::createQuickPopup(
            "Cambiar servidores",
            fmt::format("Servidor actual: {}. Elige el servidor al que quieres cambiar.", currentName),
            "RobTop",
            "GDPS",
            [currentIsGDPS](auto, bool targetIsGDPS) {
                if (targetIsGDPS == currentIsGDPS) {
                    FLAlertLayer::create(
                        "Cambiar servidores",
                        targetIsGDPS ? "Ya estás usando EDITOR GDPS." : "Ya estás usando los servidores de RobTop.",
                        "OK"
                    )->show();
                    return;
                }

                const std::string confirmation = targetIsGDPS
                    ? "Se abrirá EDITOR GDPS en gdps23.5v.pl. La primera vez el perfil empieza vacío y no se mezcla con la partida de RobTop. Si inicias sesión, los datos de esa cuenta se enviarán a este GDPS."
                    : "Se abrirán los servidores oficiales de RobTop con su partida guardada actual. El perfil y la sesión de EDITOR GDPS permanecerán separados.";

                geode::createQuickPopup(
                    "Confirmar cambio",
                    confirmation,
                    "Cancelar",
                    "Reiniciar",
                    [targetIsGDPS](auto, bool confirmed) {
                        if (!confirmed) return;

                        Mod::get()->setSavedValue(
                            editor_gdps::kGDPSProfileActiveKey,
                            targetIsGDPS
                        );
                        geode::utils::game::restart(true, false);
                    }
                );
            }
        );
    }
};
