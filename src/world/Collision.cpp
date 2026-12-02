#include "world/Collision.hpp"

namespace Collision {

    Result
    MoveAndCollide(Rectangle bounds, Vector2 delta,
                   const std::vector<Rectangle> &solids) {
        Result result = {};

        // Horizontal first, with Y still untouched.
        bounds.x += delta.x;
        for (const Rectangle &tile : solids) {
            if (CheckCollisionRecs(bounds, tile)) {
                if (delta.x > 0) {
                    bounds.x = tile.x - bounds.width;
                    result.hitRight = true;
                } else if (delta.x < 0) {
                    bounds.x = tile.x + tile.width;
                    result.hitLeft = true;
                }
            }
        }

        // Then vertical, using the already-resolved X.
        bounds.y += delta.y;
        for (const Rectangle &tile : solids) {
            if (CheckCollisionRecs(bounds, tile)) {
                if (delta.y > 0) {
                    bounds.y = tile.y - bounds.height;
                    result.hitGround = true;
                } else if (delta.y < 0) {
                    bounds.y = tile.y + tile.height;
                    result.hitCeiling = true;
                }
            }
        }

        result.position = {bounds.x, bounds.y};
        return result;
    }

} // namespace Collision
