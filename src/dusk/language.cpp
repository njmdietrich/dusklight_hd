#include "dusk/language.hpp"

#include "dusk/version.hpp"

namespace dusk::language {
namespace {

constexpr GameLanguage kEnglishOnly[] = {GameLanguage::English};
constexpr GameLanguage kJapaneseOnly[] = {GameLanguage::Japanese};
constexpr GameLanguage kPalLanguages[] = {
    GameLanguage::English,
    GameLanguage::German,
    GameLanguage::French,
    GameLanguage::Spanish,
    GameLanguage::Italian,
};
constexpr GameLanguage kWiiUsaLanguages[] = {
    GameLanguage::English,
    GameLanguage::French,
    GameLanguage::Spanish,
};

}  // namespace

std::span<const GameLanguage> available_languages(const iso::DiscInfo& info) noexcept {
    switch (info.region) {
    case iso::Region::Japan:
        return kJapaneseOnly;
    case iso::Region::Europe:
        return kPalLanguages;
    case iso::Region::NorthAmerica:
        if (tphd_active()) {
            return kPalLanguages;
        }
        if (info.platform == iso::Platform::Wii && info.revision == 2) {
            return kWiiUsaLanguages;
        }
        return kEnglishOnly;
    default:
        return kEnglishOnly;
    }
}

const char* language_name(GameLanguage language) noexcept {
    switch (language) {
    case GameLanguage::English:
        return "English";
    case GameLanguage::German:
        return "German";
    case GameLanguage::French:
        return "French";
    case GameLanguage::Spanish:
        return "Spanish";
    case GameLanguage::Italian:
        return "Italian";
    case GameLanguage::Japanese:
        return "Japanese";
    }
    return "English";
}

const char* disc_language_name(GameLanguage language, const iso::DiscInfo& info) noexcept {
    if (tphd_active() && (info.region == iso::Region::NorthAmerica || info.region == iso::Region::Europe)) {
        const bool pal = info.region == iso::Region::Europe;
        switch (language) {
        case GameLanguage::English:
            return pal ? "British English" : "American English";
        case GameLanguage::French:
            return pal ? "European French" : "Canadian French";
        case GameLanguage::Spanish:
            return pal ? "European Spanish" : "Latin American Spanish";
        default:
            break;
        }
    }
    return language_name(language);
}

const char* msg_folder() noexcept {
    using namespace version;

    switch (getSettings().game.language.getValue()) {
    case GameLanguage::German:
        return "Msgde";
    case GameLanguage::French:
        return tphd_active() && !isRegionPal() ? "Msgusfr" : "Msgfr";
    case GameLanguage::Spanish:
        return tphd_active() && !isRegionPal() ? "Msgussp" : "Msgsp";
    case GameLanguage::Italian:
        return "Msgit";
    case GameLanguage::Japanese:
        return "Msgjp";
    case GameLanguage::English:
    default:
        return isRegionPal() ? "Msguk" : "Msgus";
    }
}

}  // namespace dusk::language
