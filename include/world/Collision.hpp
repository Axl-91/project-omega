#pragma once

#include "raylib.h"
#include <vector>

namespace Collision {

    /** @brief Outcome of MoveAndCollide(). */
    struct Result {
        /// Top-left position of the body after the move.
        Vector2 position;
        ///< The body moved down and was stopped by a solid.
        bool hitGround;
        ///< The body moved up and was stopped by a solid.
        bool hitCeiling;
        /// The body moved left and was stopped by a solid.
        bool hitLeft;
        /// The body moved right and was stopped by a solid.
        bool hitRight;
    };

    /**
     * @brief Moves a rectangle by `delta`, pushing it out
     * of any solid it runs into.
     *
     * The horizontal move is resolved first and the
     * vertical one second, using the already-corrected X.
     * Resolving both axes at once would make bodies snag on
     * tile corners and mistake floor contact for wall
     * contact.
     *
     * @param bounds Current position and size of the body.
     * @param delta How far to move this frame, in pixels
     * (velocity * deltaTime).
     * @param solids Rectangles the body cannot overlap.
     * @return The final top-left position and which
     * vertical surfaces were hit.
     *
     * @note Tunneling is not handled: `delta` must stay
     * smaller than the thinnest solid (see
     * Physics::MAX_FALL_SPEED).
     */
    Result
    MoveAndCollide(Rectangle bounds, Vector2 delta,
                   const std::vector<Rectangle> &solids);

} // namespace Collision
