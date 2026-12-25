// Ocarina of Time, Ship of Harkinian.
#include "game.h"
#include "game_common.h"

const char* const GAME_EXE = "soh";
const char* const GAME_FILE_PREFIX = "SoHDiscordPresence";
const wchar_t* const GAME_SCENE_FIELD = L"sceneNum";

const KnownBuild GAME_BUILDS[] = {
    { 0x6B26FC37, 0x7E7D000, "9.3.3", { 0x1CE2000, 0x1CDD9D0, 4984, 448 } },
};
const int GAME_BUILD_COUNT = sizeof(GAME_BUILDS) / sizeof(GAME_BUILDS[0]);

Config DefaultConfig() {
    Config config;
    config.clientId = "1549071331797114930";
    config.details = "The Legend of Zelda: Ocarina of Time";
    config.state = "Playing Ship of Harkinian";
    config.largeImage = "https://i.imgur.com/uSWG02r.png";
    config.largeText = "Ocarina of Time";
    config.smallImage = "https://i.imgur.com/Bor9Gtd.png";
    config.smallText = "Made by Imashiro";
    return config;
}

// PlayState.sceneNum, the scene Link is in (soh/include/tables/scene_table.h).
static const char* AreaName(int scene) {
    switch (scene) {
        case 0x00: return "Inside the Deku Tree"; // SCENE_DEKU_TREE
        case 0x01: return "Dodongo's Cavern"; // SCENE_DODONGOS_CAVERN
        case 0x02: return "Inside Jabu-Jabu's Belly"; // SCENE_JABU_JABU
        case 0x03: return "Forest Temple"; // SCENE_FOREST_TEMPLE
        case 0x04: return "Fire Temple"; // SCENE_FIRE_TEMPLE
        case 0x05: return "Water Temple"; // SCENE_WATER_TEMPLE
        case 0x06: return "Spirit Temple"; // SCENE_SPIRIT_TEMPLE
        case 0x07: return "Shadow Temple"; // SCENE_SHADOW_TEMPLE
        case 0x08: return "Bottom of the Well"; // SCENE_BOTTOM_OF_THE_WELL
        case 0x09: return "Ice Cavern"; // SCENE_ICE_CAVERN
        case 0x0A: return "Ganon's Tower"; // SCENE_GANONS_TOWER
        case 0x0B: return "Gerudo Training Ground"; // SCENE_GERUDO_TRAINING_GROUND
        case 0x0C: return "Thieves' Hideout"; // SCENE_THIEVES_HIDEOUT
        case 0x0D: return "Inside Ganon's Castle"; // SCENE_INSIDE_GANONS_CASTLE
        case 0x0E: return "Ganon's Tower (Collapsing)"; // SCENE_GANONS_TOWER_COLLAPSE_INTERIOR
        case 0x0F: return "Inside Ganon's Castle (Collapsing)"; // SCENE_INSIDE_GANONS_CASTLE_COLLAPSE
        case 0x10: return "Treasure Chest Shop"; // SCENE_TREASURE_BOX_SHOP
        case 0x11: return "Inside the Deku Tree (Gohma)"; // SCENE_DEKU_TREE_BOSS
        case 0x12: return "Dodongo's Cavern (King Dodongo)"; // SCENE_DODONGOS_CAVERN_BOSS
        case 0x13: return "Inside Jabu-Jabu's Belly (Barinade)"; // SCENE_JABU_JABU_BOSS
        case 0x14: return "Forest Temple (Phantom Ganon)"; // SCENE_FOREST_TEMPLE_BOSS
        case 0x15: return "Fire Temple (Volvagia)"; // SCENE_FIRE_TEMPLE_BOSS
        case 0x16: return "Water Temple (Morpha)"; // SCENE_WATER_TEMPLE_BOSS
        case 0x17: return "Spirit Temple (Twinrova)"; // SCENE_SPIRIT_TEMPLE_BOSS
        case 0x18: return "Shadow Temple (Bongo Bongo)"; // SCENE_SHADOW_TEMPLE_BOSS
        case 0x19: return "Ganon's Tower (Ganondorf)"; // SCENE_GANONDORF_BOSS
        case 0x1A: return "Outside Ganon's Tower (Collapsing)"; // SCENE_GANONS_TOWER_COLLAPSE_EXTERIOR
        case 0x1B: return "Market Entrance"; // SCENE_MARKET_ENTRANCE_DAY
        case 0x1C: return "Market Entrance"; // SCENE_MARKET_ENTRANCE_NIGHT
        case 0x1D: return "Market Entrance (Ruins)"; // SCENE_MARKET_ENTRANCE_RUINS
        case 0x1E: return "Market Back Alley"; // SCENE_BACK_ALLEY_DAY
        case 0x1F: return "Market Back Alley"; // SCENE_BACK_ALLEY_NIGHT
        case 0x20: return "Market"; // SCENE_MARKET_DAY
        case 0x21: return "Market"; // SCENE_MARKET_NIGHT
        case 0x22: return "Market (Ruins)"; // SCENE_MARKET_RUINS
        case 0x23: return "Outside the Temple of Time"; // SCENE_TEMPLE_OF_TIME_EXTERIOR_DAY
        case 0x24: return "Outside the Temple of Time"; // SCENE_TEMPLE_OF_TIME_EXTERIOR_NIGHT
        case 0x25: return "Outside the Temple of Time (Ruins)"; // SCENE_TEMPLE_OF_TIME_EXTERIOR_RUINS
        case 0x26: return "Know-It-All Brothers' House"; // SCENE_KNOW_IT_ALL_BROS_HOUSE
        case 0x27: return "House of Twins"; // SCENE_TWINS_HOUSE
        case 0x28: return "Mido's House"; // SCENE_MIDOS_HOUSE
        case 0x29: return "Saria's House"; // SCENE_SARIAS_HOUSE
        case 0x2A: return "Kakariko Guest House"; // SCENE_KAKARIKO_CENTER_GUEST_HOUSE
        case 0x2B: return "Back Alley House"; // SCENE_BACK_ALLEY_HOUSE
        case 0x2C: return "Bazaar"; // SCENE_BAZAAR
        case 0x2D: return "Kokiri Shop"; // SCENE_KOKIRI_SHOP
        case 0x2E: return "Goron Shop"; // SCENE_GORON_SHOP
        case 0x2F: return "Zora Shop"; // SCENE_ZORA_SHOP
        case 0x30: return "Potion Shop (Kakariko)"; // SCENE_POTION_SHOP_KAKARIKO
        case 0x31: return "Potion Shop (Market)"; // SCENE_POTION_SHOP_MARKET
        case 0x32: return "Bombchu Shop"; // SCENE_BOMBCHU_SHOP
        case 0x33: return "Happy Mask Shop"; // SCENE_HAPPY_MASK_SHOP
        case 0x34: return "Link's House"; // SCENE_LINKS_HOUSE
        case 0x35: return "Dog Lady's House"; // SCENE_DOG_LADY_HOUSE
        case 0x36: return "Lon Lon Ranch Stable"; // SCENE_STABLE
        case 0x37: return "Impa's House"; // SCENE_IMPAS_HOUSE
        case 0x38: return "Lakeside Laboratory"; // SCENE_LAKESIDE_LABORATORY
        case 0x39: return "Carpenters' Tent"; // SCENE_CARPENTERS_TENT
        case 0x3A: return "Gravekeeper's Hut"; // SCENE_GRAVEKEEPERS_HUT
        case 0x3B: return "Great Fairy's Fountain"; // SCENE_GREAT_FAIRYS_FOUNTAIN_MAGIC
        case 0x3C: return "Fairy's Fountain"; // SCENE_FAIRYS_FOUNTAIN
        case 0x3D: return "Great Fairy's Fountain"; // SCENE_GREAT_FAIRYS_FOUNTAIN_SPELLS
        case 0x3E: return "Secret Grotto"; // SCENE_GROTTOS
        case 0x3F: return "Redead Grave"; // SCENE_REDEAD_GRAVE
        case 0x40: return "Fairy's Fountain Grave"; // SCENE_GRAVE_WITH_FAIRYS_FOUNTAIN
        case 0x41: return "Royal Family's Tomb"; // SCENE_ROYAL_FAMILYS_TOMB
        case 0x42: return "Shooting Gallery"; // SCENE_SHOOTING_GALLERY
        case 0x43: return "Temple of Time"; // SCENE_TEMPLE_OF_TIME
        case 0x44: return "Chamber of the Sages"; // SCENE_CHAMBER_OF_THE_SAGES
        case 0x45: return "Castle Courtyard"; // SCENE_CASTLE_COURTYARD_GUARDS_DAY
        case 0x46: return "Castle Courtyard"; // SCENE_CASTLE_COURTYARD_GUARDS_NIGHT
        case 0x47: return "Cutscene"; // SCENE_CUTSCENE_MAP
        case 0x48: return "Windmill & Dampe's Grave"; // SCENE_WINDMILL_AND_DAMPES_GRAVE
        case 0x49: return "Fishing Pond"; // SCENE_FISHING_POND
        case 0x4A: return "Zelda's Courtyard"; // SCENE_CASTLE_COURTYARD_ZELDA
        case 0x4B: return "Bombchu Bowling Alley"; // SCENE_BOMBCHU_BOWLING_ALLEY
        case 0x4C: return "Lon Lon Ranch Buildings"; // SCENE_LON_LON_BUILDINGS
        case 0x4D: return "Market Guard House"; // SCENE_MARKET_GUARD_HOUSE
        case 0x4E: return "Granny's Potion Shop"; // SCENE_POTION_SHOP_GRANNY
        case 0x4F: return "Ganon's Castle (Ganon)"; // SCENE_GANON_BOSS
        case 0x50: return "House of Skulltula"; // SCENE_HOUSE_OF_SKULLTULA
        case 0x51: return "Hyrule Field"; // SCENE_HYRULE_FIELD
        case 0x52: return "Kakariko Village"; // SCENE_KAKARIKO_VILLAGE
        case 0x53: return "Graveyard"; // SCENE_GRAVEYARD
        case 0x54: return "Zora's River"; // SCENE_ZORAS_RIVER
        case 0x55: return "Kokiri Forest"; // SCENE_KOKIRI_FOREST
        case 0x56: return "Sacred Forest Meadow"; // SCENE_SACRED_FOREST_MEADOW
        case 0x57: return "Lake Hylia"; // SCENE_LAKE_HYLIA
        case 0x58: return "Zora's Domain"; // SCENE_ZORAS_DOMAIN
        case 0x59: return "Zora's Fountain"; // SCENE_ZORAS_FOUNTAIN
        case 0x5A: return "Gerudo Valley"; // SCENE_GERUDO_VALLEY
        case 0x5B: return "Lost Woods"; // SCENE_LOST_WOODS
        case 0x5C: return "Desert Colossus"; // SCENE_DESERT_COLOSSUS
        case 0x5D: return "Gerudo's Fortress"; // SCENE_GERUDOS_FORTRESS
        case 0x5E: return "Haunted Wasteland"; // SCENE_HAUNTED_WASTELAND
        case 0x5F: return "Hyrule Castle"; // SCENE_HYRULE_CASTLE
        case 0x60: return "Death Mountain Trail"; // SCENE_DEATH_MOUNTAIN_TRAIL
        case 0x61: return "Death Mountain Crater"; // SCENE_DEATH_MOUNTAIN_CRATER
        case 0x62: return "Goron City"; // SCENE_GORON_CITY
        case 0x63: return "Lon Lon Ranch"; // SCENE_LON_LON_RANCH
        case 0x64: return "Outside Ganon's Castle"; // SCENE_OUTSIDE_GANONS_CASTLE
        default: return nullptr;
    }
}

Status Describe(const Snapshot& snapshot) {
    Status status;
    if (snapshot.gameMode < 0 || snapshot.gameMode > 3) return status;
    // The title screen scenery also has a PlayState: 1 is the title screen, 2 the file selection.
    if (snapshot.playState == 0 || snapshot.gameMode == 1 || snapshot.gameMode == 2) {
        status.details = "Main Menu";
        status.state = "Title Screen";
        return status;
    }
    if (snapshot.gameMode == 3) {
        status.state = "End Credits";
        return status;
    }
    int capacity = ReadAt<int16_t>(snapshot.save, 0x2E);
    int health = ReadAt<int16_t>(snapshot.save, 0x30);
    if (!ValidHearts(health, capacity)) return status;

    if (const char* area = AreaName(snapshot.scene)) status.details = area;
    // Health is stored in sixteenths of a heart, shown rounded up to the next quarter.
    status.state = FormatHearts((health + 3) / 4, capacity / 16);
    return status;
}
