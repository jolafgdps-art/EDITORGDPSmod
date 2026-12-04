#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>
#include <asp/fs/std.hpp>

#include "../ServerConfig.hpp"

#include <filesystem>
#include <string>

using namespace geode::prelude;

class $modify(EditorGDPSGameManager, GManager) {
    struct Fields {
        std::string originalFileName;
    };

    void setup() {
        const bool useGDPSProfile =
            Mod::get()->getSavedValue<bool>(editor_gdps::kGDPSProfileActiveKey, false);
        if (!useGDPSProfile) {
            return GManager::setup();
        }

        if (m_fields->originalFileName.empty()) {
            m_fields->originalFileName = m_fileName;

            const auto saveDirectory =
                geode::dirs::getSaveDir() / "gdpses" / "editor-gdps";
            const auto nativeSaveDirectory = saveDirectory.toStdPath();
            if (nativeSaveDirectory.isErr()) {
                log::error("Could not convert the isolated GDPS save path.");
            } else {
                std::error_code error;
                std::filesystem::create_directories(*nativeSaveDirectory, error);
                if (error) {
                    log::error(
                        "Could not prepare the isolated GDPS save directory: {}",
                        error.message()
                    );
                }
            }

            m_fileName = fmt::format(
                "{}/{}",
                editor_gdps::kGDPSSaveDirectory,
                m_fields->originalFileName
            );
        }

        GManager::setup();
    }
};
