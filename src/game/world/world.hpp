#pragma once

#include "chunk.hpp"

#include <unordered_map>

namespace vox {

class World {
public:
    World();
    ~World();

private:
    std::unordered_map<int, std::unique_ptr<Chunk>> chunks;
};

} // namespace vox