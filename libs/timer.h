#include "time.h"
#include <stdbool.h>

typedef struct {
  time_t start;
  time_t time;
  double interval; // timing interval in seconds. callback param is called whenever the interval time passes
  bool repeat;
  bool paused;
  void (*callback)(void*);
	void *callbackArgs;
} Timer;

Timer initTimer(float interval, bool repeat, void (*callback)(void*), void *callbackArgs);

void updateTimer(Timer *timer);
