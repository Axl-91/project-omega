#include "Physics.hpp"
#include "app/Settings.hpp"
#include "entities/Player.hpp"
#include "world/Collision.hpp"
#include <raylib.h>

namespace {
    const Settings::Values &settings() {
        return Settings::Get();
    }
} // namespace

Player::Player(Vector2 startPosition, float speed,
               Color color) {
    this->position = startPosition;

    velocity = {0, 0};
    onGround = false;
    isJumping = false;
    coyoteTimeCounter = 0.0f;

    this->width = settings().player.width;
    this->height = settings().player.height;

    this->speed = speed;
    this->color = color;
}

void Player::Update(float deltaTime, const Level &level) {
    velocity.x = 0;
    velocity.y += settings().physics.gravity * deltaTime;
    velocity.y =
        velocity.y > settings().physics.maxFallSpeed
            ? settings().physics.maxFallSpeed
            : velocity.y;

    // Sliding down a wall: in the air, falling, and pushing
    // into the wall touched last frame. The fall is capped
    // at a slower speed.
    bool pushingIntoWall =
        (wallContact > 0 && IsKeyDown(KEY_D)) ||
        (wallContact < 0 && IsKeyDown(KEY_A));

    isWallSliding =
        !onGround && velocity.y > 0 && pushingIntoWall;

    if (isWallSliding &&
        velocity.y > settings().physics.wallSlideSpeed) {
        velocity.y = settings().physics.wallSlideSpeed;
    }

    if (onGround) {
        coyoteTimeCounter = settings().physics.coyoteTime;
    } else {
        coyoteTimeCounter -= deltaTime;
        if (coyoteTimeCounter < 0.0f)
            coyoteTimeCounter = 0.0f;
    }
    bool canJump = onGround || coyoteTimeCounter > 0.0f;

    if (IsKeyPressed(KEY_SPACE) && canJump) {
        velocity.y = -settings().physics.jumpForce;
        isJumping = true;
        coyoteTimeCounter = 0.0f;
    }

    if (IsKeyReleased(KEY_SPACE) && isJumping &&
        velocity.y < 0) {
        velocity.y *= settings().physics.jumpCutMultiplier;
        isJumping = false;
    }

    if (IsKeyDown(KEY_D))
        velocity.x += speed;
    if (IsKeyDown(KEY_A))
        velocity.x -= speed;

    Vector2 delta = {velocity.x * deltaTime,
                     velocity.y * deltaTime};
    Collision::Result result = Collision::MoveAndCollide(
        GetBounds(), delta, level.GetSolidTiles());

    wallContact =
        result.hitRight ? 1 : (result.hitLeft ? -1 : 0);

    position = result.position;
    onGround = result.hitGround;
    if (result.hitGround)
        isJumping = false;
    if (result.hitGround || result.hitCeiling)
        velocity.y = 0;
}

void Player::Respawn(Vector2 spawnPoint) {
    // spawnPoint is where the feet go (bottom-center). The
    // skin keeps the player from starting exactly flush
    // with the floor, same as in room transitions.
    position = {spawnPoint.x -
                    settings().player.width / 2.0f,
                spawnPoint.y - settings().player.height -
                    Physics::COLLISION_EPSILON};
    velocity = {0.0f, 0.0f};
    onGround = false;
    isJumping = false;
    coyoteTimeCounter = 0.0f;
    wallContact = 0;
    isWallSliding = false;
}

void Player::Draw() const {
    Color drawColor = isWallSliding ? ORANGE : color;

    DrawRectangleV(position, {width, height}, drawColor);
}
