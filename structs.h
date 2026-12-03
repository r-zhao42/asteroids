#include "raylib.h"

typedef enum { UP, RIGHT, DOWN, LEFT } Direction;

typedef enum { CIRCLE, RECTANGLE, TRIANGLE } CollisionShapeType;

typedef struct {
  CollisionShapeType type;
} CollisionShapeCommon;

typedef struct {
  CollisionShapeType type;
	float theta;
  Vector2 p1;
  Vector2 p2;
  Vector2 p3;
} Triangle;

typedef struct {
  CollisionShapeType type;
  float rad;
} Circle;

typedef struct {
  CollisionShapeType type;
  float h;
  float w;
} Rect;

typedef union {
  CollisionShapeCommon common;
  Triangle triangle;
  Rect rectangle;
  Circle circle;
} CollisionShape;

typedef enum { PLAY, START, GAME_OVER } GameScreen;

typedef struct {
	Vector2 p;
  float theta;
  float dTheta;
  float v;
  float vx;
  float vy;
  float acceleration;
  CollisionShape collisionShape;
} Player;

typedef struct {
	Vector2 p;
  float v;
  float theta;
  int uuid;
  bool shouldDespawn;
  CollisionShape collisionShape;
} Object;

