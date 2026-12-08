#include "bootKick.hpp"

#include <Eendgine/audio.hpp>

#include "collision.hpp"
#include "facing.hpp"
#include "treyParticles.hpp"

constexpr float KICK_DEFAULT_RADIUS = 7.5f;
constexpr float KICK_DEFAULT_OFFSET = 3.0f;
constexpr int KICK_DEFAULT_NUMBER = 1;

// traits
BootKickTraits::BootKickTraits(float kick_offset, float kick_radius, int kick_number)
    : kick_offset(kick_offset), kick_radius(kick_radius), kick_number(kick_number) {};

BootKickTraits& BootKickTraits::operator+=(const BootKickTraits& rhs) {
    kick_offset += rhs.kick_offset;
    kick_radius += rhs.kick_radius;
    kick_number += rhs.kick_number;
    return *this;
}

BootKickTraits& BootKickTraits::operator-=(const BootKickTraits& rhs) {
    kick_offset -= rhs.kick_offset;
    kick_radius -= rhs.kick_radius;
    kick_number -= rhs.kick_number;
    return *this;
}

// item
BootKickItem::BootKickItem(float kick_offset, float kick_radius, int kick_number)
    : traits(kick_offset, kick_radius, kick_number) {};

// circle
BootKick::BootKick()
    : boot_rotation(1.0f, 0.0f),
      trait_queue(BootKickTraits(KICK_DEFAULT_OFFSET, KICK_DEFAULT_RADIUS, KICK_DEFAULT_NUMBER)) {

    // item_traits.emplace(0.0f, 0.0f, 0.0f); // DEBUG
}

BootKick::~BootKick() {}

void BootKick::update() { trait_queue.update(); }

void BootKick::kick(Eend::Point position, Direction direction, float& upVelocity) const {
    upVelocity = 20.0f;

    switch (trait_queue.getTraitsTotal().kick_number) {
    case 1:
        Eend::Particles::get().create(position, 2, getKickParticleProperties(direction));
        break;
    case 2:
        Eend::Particles::get().create(position, 2, getKickParticleProperties(direction + 1));
        Eend::Particles::get().create(position, 2, getKickParticleProperties(direction - 1));
        break;
    case 3:
        Eend::Particles::get().create(position, 2, getKickParticleProperties(direction));
        Eend::Particles::get().create(position, 2, getKickParticleProperties((-direction) + 1));
        Eend::Particles::get().create(position, 2, getKickParticleProperties((-direction) - 1));
        break;
    default:
        Eend::Particles::get().create(position, 2, getKickParticleProperties(direction));
        Eend::Particles::get().create(position, 2, getKickParticleProperties(-direction));
        Eend::Particles::get().create(position, 2, getKickParticleProperties((-direction) + 2));
        Eend::Particles::get().create(position, 2, getKickParticleProperties((-direction) - 2));
        break;
    }

    Eend::Particles::get().create(position, 5, getJumpParticleProperties());
    Eend::Audio::get().playNoise("resources/noises/Quack_Fart_Noise_44k.wav", 100.0f);
}

void BootKick::hit(Eend::Point trey_position, Direction direction, Dog& dog) const {
    const BootKickTraits traits_total = trait_queue.getTraitsTotal();
    const int kick_number = trait_queue.getTraitsTotal().kick_number;

    Eend::Vector2D offsetVector = vectorFromDirection(direction) * traits_total.kick_offset;
    Eend::Point sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
    Eend::Sphere kickSphere(trey_position + sphereOffset, traits_total.kick_radius);

    bool kicked = false;

    // TODO sphere collision is bad, but so is pie slice collision
    // I think I want a slice with a fatter base. Figure out what feels good there
    if (kick_number == 1) {
        offsetVector = vectorFromDirection(direction) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

    } else if (kick_number == 2) {
        offsetVector = vectorFromDirection(direction + 1) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

        offsetVector = vectorFromDirection(direction + 1) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

    } else if (kick_number == 3) {
        offsetVector = vectorFromDirection(direction) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

        offsetVector = vectorFromDirection(-direction + 1) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

        offsetVector = vectorFromDirection(-direction - 1) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

    } else {
        offsetVector = vectorFromDirection(direction) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

        offsetVector = vectorFromDirection(-direction) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

        offsetVector = vectorFromDirection(-direction + 2) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);

        offsetVector = vectorFromDirection(-direction - 2) * traits_total.kick_offset;
        sphereOffset = Eend::Vector(offsetVector.x, offsetVector.y, 0.0f);
        kickSphere = Eend::Sphere(trey_position + sphereOffset, traits_total.kick_radius);
        kicked |= pointOnSphere(dog.getPosition3d(), kickSphere);
    }

    if (kicked) {
        dog.kick(glm::normalize(dog.getPosition3d() - trey_position));
        dog.giveDamage(1);
    }
}

void BootKick::addTraits(BootKickTraits newTraits, std::filesystem::path texture) {
    trait_queue.addTrait(newTraits, texture);
}

void BootKick::popTraits() { trait_queue.popTrait(); }

void BootKick::emptyTraits() { trait_queue.emptyTraits(); }
