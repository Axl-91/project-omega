#include "Config.hpp"
#include "Physics.hpp"
#include "entities/Player.hpp"
#include <raylib.h>

Player::Player(Vector2 startPosition, float speed,
               Color color) {
    this->position = startPosition;

    velocity = {0, 0};
    onGround = false;
    isJumping = false;
    coyoteTimeCounter = 0.0f;

    this->width = Config::PLAYER_WIDTH;
    this->height = Config::PLAYER_HEIGHT;

    this->speed = speed;
    this->color = color;
}

void Player::Update(float deltaTime, const Level &level) {
    float distance = speed * deltaTime;
    std::vector<Rectangle> solids = level.GetSolidTiles();
    Rectangle playerRect = {position.x, position.y, width,
                            height};

    velocity.x = 0;
    velocity.y += Physics::GRAVITY * deltaTime;
    velocity.y = velocity.y > Physics::MAX_FALL_SPEED
                     ? Physics::MAX_FALL_SPEED
                     : velocity.y;

    if (onGround) {
        coyoteTimeCounter = Physics::COYOTE_TIME;
    } else {
        coyoteTimeCounter -= deltaTime;
        if (coyoteTimeCounter < 0.0f)
            coyoteTimeCounter = 0.0f;
    }
    bool canJump = onGround || coyoteTimeCounter > 0.0f;

    if (IsKeyPressed(KEY_SPACE) && canJump) {
        velocity.y = -Physics::JUMP_FORCE;
        isJumping = true;
        coyoteTimeCounter = 0.0f;
    }

    if (IsKeyReleased(KEY_SPACE) && isJumping &&
        velocity.y < 0) {
        velocity.y *= Physics::JUMP_CUT_MULTIPLIER;
        isJumping = false;
    }

    if (IsKeyDown(KEY_D))
        velocity.x += speed;
    if (IsKeyDown(KEY_A))
        velocity.x -= speed;

    // --- Horizontal movement + collision ---
    float moveX = velocity.x * deltaTime;
    position.x += moveX;
    playerRect.x = position.x;

    for (const Rectangle &tile : solids) {
        if (CheckCollisionRecs(playerRect, tile)) {
            if (moveX > 0) {
                position.x = tile.x - width;
            } else if (moveX < 0) {
                position.x = tile.x + tile.width;
            }
            playerRect.x = position.x;
        }
    }

    // --- Vertical movement + collision ---
    float moveY = velocity.y * deltaTime;
    position.y += moveY;
    playerRect.y = position.y;

    onGround = false;

    for (const Rectangle &tile : solids) {
        if (CheckCollisionRecs(playerRect, tile)) {
            if (moveY > 0) {
                position.y = tile.y - height;
                onGround = true;
                isJumping = false;
            } else if (moveY < 0) {
                position.y = tile.y + tile.height;
            }
            playerRect.y = position.y;
            velocity.y = 0;
        }
    }
}

void Player::Respawn(Vector2 spawnPoint) {
    // spawnPoint is where the feet go (bottom-center). The
    // skin keeps the player from starting exactly flush
    // with the floor, same as in room transitions.
    position = {spawnPoint.x - Config::PLAYER_WIDTH / 2.0f,
                spawnPoint.y - Config::PLAYER_HEIGHT -
                    Physics::COLLISION_EPSILON};
    velocity = {0.0f, 0.0f};
    onGround = false;
    isJumping = false;
    coyoteTimeCounter = 0.0f;
}

void Player::Draw() const {
    DrawRectangleV(position, {width, height}, color);
}
