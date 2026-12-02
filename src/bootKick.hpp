#pragma once

#include <glm/ext/quaternion_transform.hpp>
#include <queue>

#include <Eendgine/frameLimiter.hpp>

#include "dog.hpp"
#include "facing.hpp"
#include "traitQueue.hpp"

namespace Eend = Eendgine;

class BootKickTraits {
    public:
        BootKickTraits() = default;
        BootKickTraits(float kick_offset, float kick_radius, int kick_number);

        BootKickTraits& operator+=(const BootKickTraits& rhs);
        BootKickTraits& operator-=(const BootKickTraits& rhs);

        float kick_offset;
        float kick_radius;
        int kick_number;
};

class BootKickItem {
    public:
        BootKickItem(float kick_offset, float kick_radius, int kick_number);
        const BootKickTraits traits;

    private:
};

class BootKick { // TODO particle system that follows boot!
    public:
        BootKick();
        ~BootKick();
        BootKick(const BootKick&) = delete;
        BootKick& operator=(const BootKick&) = delete;

        void update();

        void kick(Eend::Point position, Direction direction, float& upVelocity) const;
        void hit(Eend::Point trey_position, Direction direction, Dog& dog) const;

        void addTraits(BootKickTraits newTraits, std::filesystem::path texture);
        void popTraits();
        void emptyTraits();

    private:
        Eend::Point boot_position;
        Eend::Vector2D boot_rotation;

        TraitQueue<BootKickTraits, 220.0f> trait_queue;
};
