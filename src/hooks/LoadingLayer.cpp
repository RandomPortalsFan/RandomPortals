

#include <Geode/modify/LoadingLayer.hpp>

using namespace geode::prelude;

class $modify(LoadingLayer) {
    bool init(bool refresh) {
        if (!LoadingLayer::init(refresh))
            return false;

        auto resourcesDir = Mod::get()->getResourcesDir();
        auto zipFilePath = resourcesDir / "RandomPortals.zip";
        auto unzipDir = resourcesDir / "RandomPortals";

        if (!asp::fs::exists(unzipDir)) {
            auto unzipRes = utils::file::Unzip::intoDir(zipFilePath, unzipDir);
            if (unzipRes.isErr()) {
                log::error("Failed to extract random portal textures: {}", unzipRes.unwrapErr());
                return true;
            }
        }

        auto unzipDirStr = unzipDir.string();

        CCFileUtils::get()->addTexturePack(
            CCTexturePack{.m_id = this->getID(), .m_paths = {unzipDirStr}});

        auto GM = GameManager::sharedState();

        if (!GM->getUGV("30")) {
            GM->setUGV("30", true);
        }

        return true;
    }
};
