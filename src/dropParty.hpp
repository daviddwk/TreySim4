#pragma once

#include "dropParty.hpp"

#include <Eendgine/entityBatches.hpp>
#include <Eendgine/timer.hpp>
#include <Eendgine/types.hpp>

#include <chrono>
#include <filesystem>
#include <optional>
#include <string>

#include "bootCircle.hpp"
#include "bootKick.hpp"
#include "bootThrow.hpp"
#include "terrain.hpp"

namespace Eend = Eendgine;

class Item { // TODO item is not really needed anymore
    public:
        Item(Eend::Point position, std::filesystem::path texture);
        ~Item();

        Item(const Item& other) noexcept;
        Item& operator=(const Item& other) noexcept;

        Eend::Point getPosition();

    private:
        void construct();

        Eend::Point position;
        Eend::BoardId sprite;

        std::filesystem::path texture;
};

class DropParty {
        enum class Type { Kick, Circle, Throw };
        union Traits {
                Traits() = default;
                Traits(BootCircleTraits traits) : boot_circle(traits) {};
                Traits(BootThrowTraits traits) : boot_throw(traits) {};
                Traits(BootKickTraits traits) : boot_kick(traits) {};
                BootCircleTraits boot_circle;
                BootThrowTraits boot_throw;
                BootKickTraits boot_kick;
        };
        class Spawn {
            public:
                Spawn(
                    Tile position, std::filesystem::path texture, Type type, Traits traits,
                    std::optional<std::chrono::milliseconds> frequency)
                    : tile(position), texture(texture), type(type), traits(traits),
                      item(std::nullopt),
                      timer(
                          frequency ? std::optional<Eend::Timer>(frequency->count() / 1000.0f)
                                    : std::nullopt) {};
                const Tile tile;
                std::filesystem::path texture;
                const Type type;
                const Traits traits;
                std::optional<Item> item;
                std::optional<Eend::Timer> timer;
        };

    public:
        DropParty(std::filesystem::path parkPath);
        void update();
        void spawn(std::string tag);

        void setWaveIdx(int waveIdx);
        void nextWave();

    private:
        void spawnItem(Spawn& spawn);

        std::vector<Spawn> m_spawns;
        std::map<std::string, std::vector<Spawn>::size_type> m_spawnMap;
};
