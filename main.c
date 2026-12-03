#include "math.h"
#include "raylib.h"
#include "stdlib.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#include "./libs/list.h"
#include "./libs/timer.h"
#include "./structs.h"

typedef struct {
  List asteroidList;
  List bulletList;
  List timerList;
  Player player;
  int gameScreen;
  int score;
} GameState;

const float MAX_PLAYER_VELOCITY = 500.0;
const float DEFAULT_BULLET_VELOCITY = 800.0;
const float DEFAULT_ASTEROID_COLLISION_SIZE = 50.0;
const float DEFAULT_BULLET_COLLISION_SIZE = 10.0;
const float ASTEROID_SPAWN_GAP = DEFAULT_ASTEROID_COLLISION_SIZE;
const float PLAYER_HEIGHT = 10.0;
const float PLAYER_WIDTH = 5.0;

Vector2 rotateVector(Vector2 vect, float theta) {
  float newX = vect.x * cosf(theta) - vect.y * sinf(theta);
  float newY = vect.x * sinf(theta) + vect.y * cosf(theta);
  Vector2 result = {newX, newY};
  return result;
}

bool checkRectTriangleCollision(Rect rect, Triangle tri, Vector2 rectPos,
                                Vector2 triPos) {
  // TODO, this doesn't work
  Vector2 top_left = {rectPos.x, rectPos.y};
  Vector2 top_right = {rectPos.x + rect.w, rectPos.y};
  Vector2 bottom_left = {rectPos.x, rectPos.y + rect.h};
  Vector2 bottom_right = {rectPos.x + rect.w, rectPos.y + rect.h};

  if (CheckCollisionPointTriangle(top_left, tri.p1, tri.p2, tri.p3) ||
      CheckCollisionPointTriangle(top_right, tri.p1, tri.p2, tri.p3) ||
      CheckCollisionPointTriangle(bottom_left, tri.p1, tri.p2, tri.p3) ||
      CheckCollisionPointTriangle(bottom_right, tri.p1, tri.p2, tri.p3)) {
    return true;
  }

  if (CheckCollisionPointRec(
          tri.p1, (Rectangle){rectPos.x, rectPos.y, rect.w, rect.h}) ||
      CheckCollisionPointRec(
          tri.p2, (Rectangle){rectPos.x, rectPos.y, rect.w, rect.h}) ||
      CheckCollisionPointRec(
          tri.p3, (Rectangle){rectPos.x, rectPos.y, rect.w, rect.h})) {
    return true;
  }
  return false;
}

bool checkRectRectCollision(Rect a, Rect b, Vector2 aPos, Vector2 bPos) {
  int a_left = aPos.x;
  int a_right = aPos.x + a.w;
  int a_top = aPos.y;
  int a_bottom = aPos.y + a.h;

  int b_left = bPos.x;
  int b_right = bPos.x + b.w;
  int b_top = bPos.y;
  int b_bottom = bPos.y + b.h;

  if (a_right > b_left && a_left < b_right && a_bottom > b_top &&
      a_top < b_bottom) {
    return true;
  };
  return false;
}

void spawnAsteroid(void *state) {
  GameState *gameState = state;
  List *asteroidList = &gameState->asteroidList;

  /*
   * we initalize the x and y to be in a random point on the screen
   * Then, we randomly push the astroid spawn to the top, left, bottom, or right
   * of the screen
   */
  float x = rand() % GetScreenWidth();
  float y = rand() % GetScreenHeight();

  float direction = rand() % 4;
  if (direction == UP) {
    y = 0 - ASTEROID_SPAWN_GAP;
  } else if (direction == DOWN) {
    y = GetScreenHeight() + ASTEROID_SPAWN_GAP;
  } else if (direction == RIGHT) {
    x = GetScreenWidth() + ASTEROID_SPAWN_GAP;
  } else if (direction == LEFT) {
    x = 0 - ASTEROID_SPAWN_GAP;
  }

  float ax = x - rand() % GetScreenWidth();
  float ay = y - rand() % GetScreenHeight();
  float bx = ax;
  float by = 0;
  float tx = 0;
  float ty = 0;

  float adj = ay;
  float opp = ax;
  float theta = atan(opp / adj);

  if (ay > 0) {
    theta += PI;
  }

  float size = (float)(rand() % 100 + 30);

  CollisionShape collisionRect = {
      .rectangle.type = RECTANGLE, .rectangle.w = size, .rectangle.h = size};

  Object asteroid = (Object){
      x, y, size, theta, rand(), false, .collisionShape = collisionRect};

  append(asteroidList, &asteroid, sizeof asteroid);
}

void drawObjects(List *objectList) {
  for (int i = 0; i < objectList->count; i++) {
    Object *objectPtr = get(objectList, i);
    DrawRectangle(objectPtr->p.x, objectPtr->p.y,
                  objectPtr->collisionShape.rectangle.w,
                  objectPtr->collisionShape.rectangle.h, BLACK);
  }
}

void boundPlayerInScreen(Player *player) {
  int screenWidth = GetScreenWidth();
  int screenHeight = GetScreenHeight();
  if (player->p.x < 0.0) {
    player->p.x = 0.0;
    player->vx = 0.0;
  }
  if (player->p.x > screenWidth) {
    player->p.x = screenWidth;
    player->vx = 0.0;
  }
  if (player->p.y < 0.0) {
    player->p.y = 0.0;
    player->vy = 0.0;
  }
  if (player->p.y > screenHeight) {
    player->p.y = screenHeight;
    player->vy = 0.0;
  }
}
void applyDrag(Player *player, float drag, float dt) {
  float newVx = fmax(fabs(player->vx) - drag * dt, 0.0);
  if (player->vx > 0.0) {
    player->vx = newVx;
  } else {
    player->vx = -newVx;
  }
  float newVy = fmax(fabs(player->vy) - drag * dt, 0.0);
  if (player->vy > 0.0) {
    player->vy = newVy;
  } else {
    player->vy = -newVy;
  }
}

CollisionShape getPlayerTriangle(Player player) {
  Vector2 v1 =
      rotateVector((Vector2){.x = 0.0, .y = PLAYER_HEIGHT}, -player.theta);
  Vector2 v2 = rotateVector((Vector2){.x = +PLAYER_WIDTH, .y = -PLAYER_WIDTH},
                            -player.theta);
  Vector2 v3 = rotateVector((Vector2){.x = -PLAYER_WIDTH, .y = -PLAYER_WIDTH},
                            -player.theta);
  v1.x += player.p.x;
  v1.y += player.p.y;
  v2.x += player.p.x;
  v2.y += player.p.y;
  v3.x += player.p.x;
  v3.y += player.p.y;

  CollisionShape playerTriangle = {.triangle.type = TRIANGLE,
                                   .triangle.p1 = v1,
                                   .triangle.p2 = v2,
                                   .triangle.p3 = v3};
  return playerTriangle;
}

bool checkCollision(CollisionShape a, CollisionShape b, Vector2 aPos,
                    Vector2 bPos) {
  switch (a.common.type) {
  case RECTANGLE:
    switch (b.common.type) {
    case RECTANGLE:
      return checkRectRectCollision(a.rectangle, b.rectangle, aPos, bPos);
      break;
    case TRIANGLE:
      return checkRectTriangleCollision(a.rectangle, b.triangle, aPos, bPos);
      break;
    case CIRCLE:
      return false; // TODO
      break;
    }
    return false;
    break;
  case TRIANGLE:
    switch (b.common.type) {
    case RECTANGLE:
      return checkRectTriangleCollision(b.rectangle, a.triangle, bPos, aPos);
    case TRIANGLE:
      return false; // TODO;
    case CIRCLE:
      return false; // TODO
    }
    break;
  case CIRCLE:
    break; // TODO
  }
  return false;
}

void incrementScore(void *state) {
  GameState *gameState = state;

  gameState->score += 1;
}

void splitAsteroid(Object *asteroid, GameState *gameState) {
  // Assuming asteroids don't collide with each other

  if (asteroid->collisionShape.rectangle.h < 40.0) {
    return;
  }
  float px = asteroid->p.x;
  float py = asteroid->p.y;
  float pv = asteroid->v;
  float ptheta = asteroid->theta;
  // Assume we are using rect
  CollisionShape shape = asteroid->collisionShape;
  shape.rectangle.h = shape.rectangle.h / 2;
  shape.rectangle.w = shape.rectangle.w / 2;

  Object newAsteroid1 =
      (Object){px, py, pv, ptheta + PI / 8, rand(), true, shape};
  Object newAsteroid2 =
      (Object){px, py, pv, ptheta - PI / 8, rand(), true, shape};

  append(&gameState->asteroidList, &newAsteroid1, sizeof newAsteroid1);
  append(&gameState->asteroidList, &newAsteroid2, sizeof newAsteroid2);
}

GameState *initializeGameState() {
  GameState *gameStatePtr = malloc(sizeof(GameState));
  float asteroidInterval = 1.0;

  Player player = {
      .p = {.x = GetScreenWidth() / 2.0, .y = GetScreenHeight() / 2.0},
      .theta = 0.0f,
      .v = 0.0f,
      .acceleration = 0.0f,
      .dTheta = 2.0 * PI};

  List bulletList = initList(sizeof(Object));
  List asteroidList = initList(sizeof(Object));
  List timerList = initList(sizeof(Timer));
  Timer asteroidTimer =
      initTimer(asteroidInterval, true, spawnAsteroid, gameStatePtr);
  append(&timerList, &asteroidTimer, sizeof asteroidTimer);
  Timer scoreTimer = initTimer(1.0, true, incrementScore, gameStatePtr);
  append(&timerList, &scoreTimer, sizeof scoreTimer);

  gameStatePtr->asteroidList = asteroidList;
  gameStatePtr->bulletList = bulletList;
  gameStatePtr->player = player;
  gameStatePtr->gameScreen = START;
  gameStatePtr->score = 0;
  gameStatePtr->timerList = timerList;

  return gameStatePtr;
}

int main() {

  int screenWidth = 1600;
  int screenHeight = 800;
  InitWindow(screenWidth, screenHeight, "Asteroids!");
  SetTargetFPS(60);
  GameState *gameState = initializeGameState();

  while (!WindowShouldClose()) {
    switch (gameState->gameScreen) {
    case PLAY:
      for (int i = 0; i < gameState->timerList.count; i++) {
        updateTimer(get(&gameState->timerList, i));
      }

      float dt = GetFrameTime();

      // ------ Player input -----
      if (IsKeyDown(KEY_RIGHT)) {
        gameState->player.theta -= gameState->player.dTheta * dt;
      }

      if (IsKeyDown(KEY_LEFT)) {
        gameState->player.theta += gameState->player.dTheta * dt;
      }

      if (IsKeyPressed(KEY_SPACE)) {
        CollisionShape collisionRect = {
            .rectangle.type = RECTANGLE,
            .rectangle.h = DEFAULT_BULLET_COLLISION_SIZE,
            .rectangle.w = DEFAULT_BULLET_COLLISION_SIZE};

        Object bullet = {gameState->player.p.x,
                         gameState->player.p.y,
                         DEFAULT_BULLET_VELOCITY,
                         gameState->player.theta,
                         rand(),
                         .collisionShape = collisionRect};
        append(&gameState->bulletList, &bullet, sizeof bullet);
      }

      if (IsKeyDown(KEY_UP)) {
        gameState->player.acceleration = 400.0;
        gameState->player.vx += fmin(gameState->player.acceleration *
                                         sinf(gameState->player.theta) * dt,
                                     MAX_PLAYER_VELOCITY);
        gameState->player.vy += fmin(gameState->player.acceleration *
                                         cosf(gameState->player.theta) * dt,
                                     MAX_PLAYER_VELOCITY);

      } else if (IsKeyDown(KEY_DOWN)) {
        gameState->player.acceleration = 0.0;
        gameState->player.vx += (gameState->player.vx > 0 ? -400 : 400) * dt;
        gameState->player.vy += (gameState->player.vy > 0 ? -400 : 200) * dt;
      } else {
        // Apply drag togameState->player velocity, making sure that velocity in
        // either direction can't go in the negative direction
        gameState->player.acceleration = 0.0;
        applyDrag(&gameState->player, 200.0, dt);
      }

      gameState->player.p.x += gameState->player.vx * dt;
      gameState->player.p.y += gameState->player.vy * dt;

      boundPlayerInScreen(&gameState->player);

      CollisionShape playerTriangle = getPlayerTriangle(gameState->player);
      gameState->player.collisionShape = playerTriangle;

      // ----- Bullet updates ------
      int bulletIndex = 0;
      while (bulletIndex < gameState->bulletList.count) {
        Object *bulletPtr = get(&gameState->bulletList, bulletIndex);
        float bulletDx = bulletPtr->v * sinf(bulletPtr->theta) * dt;
        float bulletDy = bulletPtr->v * cosf(bulletPtr->theta) * dt;
        bulletPtr->p.x += bulletDx;
        bulletPtr->p.y += bulletDy;

        bulletPtr->p.x += bulletDx;
        bulletPtr->p.y += bulletDy;
        if (bulletPtr->p.x < 0 || bulletPtr->p.x > screenWidth ||
            bulletPtr->p.y < 0 || bulletPtr->p.y > screenHeight) {
          uremove(&gameState->bulletList, bulletIndex);
        } else {
          bulletIndex++;
        }
      }

      // ----- Asteroid updates ------
      int asteroidIndex = 0;
      while (asteroidIndex < gameState->asteroidList.count) {
        Object *asteroidPtr = get(&gameState->asteroidList, asteroidIndex);
        float asteroidDx = asteroidPtr->v * sinf(asteroidPtr->theta) * dt;
        float asteroidDy = asteroidPtr->v * cosf(asteroidPtr->theta) * dt;

        asteroidPtr->p.x += asteroidDx;
        asteroidPtr->p.y += asteroidDy;
        asteroidPtr->p.x += asteroidDx;
        asteroidPtr->p.y += asteroidDy;

        Object *asteroid = get(&gameState->asteroidList, asteroidIndex);

        if (checkCollision(asteroid->collisionShape,
                           gameState->player.collisionShape, asteroid->p,
                           gameState->player.p)) {
          printf("Game over\n");
          gameState->gameScreen = GAME_OVER;
        }
        // Check collision with bullet
        bool isBulletColliding = false;
        for (int i = 0; i < gameState->bulletList.count; i++) {
          Object *bullet = get(&gameState->bulletList, i);
          if (checkCollision(asteroid->collisionShape, bullet->collisionShape,
                             asteroid->p, bullet->p)) {
            uremove(&gameState->bulletList, i);
            isBulletColliding = true;
            break;
          }
        }
        if (isBulletColliding) {
          splitAsteroid(uremove(&gameState->asteroidList, asteroidIndex),
                        gameState);
          gameState->score += 20;
          continue;
        }

        // Check collision with screen edge. Asteroids spawn out of the screen,
        // so they need to not despawn as soon as they spawn. Track that with a
        // bool and set it to true when they come onto the screen
        if ((asteroidPtr->p.x < 0 || asteroidPtr->p.x > screenWidth ||
             asteroidPtr->p.y < 0 || asteroidPtr->p.y > screenHeight) &&
            asteroid->shouldDespawn) {
          uremove(&gameState->asteroidList, asteroidIndex);
        } else if (asteroidPtr->p.x > 0 && asteroidPtr->p.x < screenWidth &&
                   asteroidPtr->p.y > 0 && asteroidPtr->p.y < screenHeight) {
          asteroid->shouldDespawn = true;
          asteroidIndex++;
        } else {
          asteroidIndex++;
        }
      }

      // ------- Drawing ---------
      BeginDrawing();
      ClearBackground(RAYWHITE);
      char scoreStr[8];
      sprintf(scoreStr, "%i", gameState->score);
      DrawText(scoreStr, 10, 10, 20, BLACK);
      DrawTriangle(playerTriangle.triangle.p1, playerTriangle.triangle.p2,
                   playerTriangle.triangle.p3, MAROON);
      drawObjects(&gameState->bulletList);
      drawObjects(&gameState->asteroidList);

      EndDrawing();
      break;
    case GAME_OVER:
      BeginDrawing();
      ClearBackground(RAYWHITE);
      DrawText("Game Over", screenWidth / 2, screenHeight / 2, 20, BLACK);
      EndDrawing();
      break;
    case START:
      if (IsKeyPressed(KEY_SPACE)) {
				gameState->gameScreen = PLAY;
      }

      BeginDrawing();
      ClearBackground(RAYWHITE);
      DrawText("Start", screenWidth / 2, screenHeight / 2, 20, BLACK);
      EndDrawing();
      break;
    }
  }

  freeList(gameState->bulletList);
  freeList(gameState->asteroidList);
  CloseWindow();
}
