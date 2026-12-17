#include "park.hpp"
#include "puppyMill.hpp"
#include "trey.hpp"

const std::filesystem::path parksPath = std::filesystem::path("resources/parks");

// should be path to park format, not png height map
Park::Park(std::filesystem::path parkPath)
    : m_terrain(std::make_unique<Terrain>(parksPath / parkPath)),
      m_puppyMill(std::make_unique<PuppyMill>(parksPath / parkPath)),
      m_dropParty(std::make_unique<DropParty>(parksPath / parkPath)), m_path(parksPath / parkPath) {
}

void Park::construct(std::filesystem::path parkPath) {
    assert(m_instance == nullptr);
    m_instance = new Park(parkPath);
}

void Park::destruct() {
    assert(m_instance != nullptr);
    delete m_instance;
    m_instance = nullptr;
}

Park& Park::get() {
    assert(m_instance != nullptr);
    return *m_instance;
}

void Park::update(bool activeCutscene) {

    m_terrain->update();

    if (!activeCutscene) {

        m_puppyMill->update();
        m_dropParty->update();

        if (m_nextParkPath) {
            m_terrain.reset(new Terrain(parksPath / *m_nextParkPath));
            // after because then the new spawn is set
            Park::reset();
        }

        m_nextParkPath = std::nullopt;
    }
}

void Park::reset() {
    m_puppyMill.reset(new PuppyMill(m_path));
    m_dropParty.reset(new DropParty(m_path));
    Trey::get().setPosition(m_terrain->getSpawn());
}

bool Park::setWaveIdx(int waveIdx) {
    // TODO could make this better but eh
    m_dropParty->setWaveIdx(waveIdx);
    return m_puppyMill->setWaveIdx(waveIdx);
}

bool Park::nextWave() {
    m_dropParty->nextWave();
    return m_puppyMill->nextWave();
}

unsigned int Park::getNumDogsKilled() { return m_puppyMill->getNumKilled(); }

int Park::getNumDogs() { return m_puppyMill->getNumDogs(); }

int Park::getWaveIdx() { return m_puppyMill->getWaveIdx(); }

void Park::spawnItem(std::string tag) { m_dropParty->spawn(tag); }

void Park::setTerrain(std::filesystem::path parkPath) { m_nextParkPath = parkPath; }

void Park::playgroundEnable(const std::string& playgroundName) {
    m_terrain->playgroundEnable(playgroundName);
}

void Park::playgroundDisable(const std::string& playgroundName) {
    m_terrain->playgroundDisable(playgroundName);
}

bool Park::playgroundIsEnabled(const std::string& playgroundName) {
    return m_terrain->playgroundIsEnabled(playgroundName);
}

void Park::playgroundToggle(const std::string& playgroundName) {
    m_terrain->playgroundToggle(playgroundName);
}

bool Park::colliding(Eend::Point2D point) { return m_terrain->colliding(point); };

float Park::getHeight() { return m_terrain->getHeight(); }

float Park::getWidth() { return m_terrain->getWidth(); }

Eend::Point Park::getSpawn() { return m_terrain->getSpawn(); }

float Park::elevationAtPoint(Eend::Point2D point) { return m_terrain->elevationAtPoint(point); }

Eend::Point Park::positionAtTile(Tile tile) { return m_terrain->positionAtTile(tile); }

Eend::Point Park::positionAtTile(Tile tile, float heightOffset) {
    return m_terrain->positionAtTile(tile, heightOffset);
}
