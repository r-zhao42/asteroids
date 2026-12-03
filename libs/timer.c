#include "timer.h"
#include "stdbool.h"

Timer initTimer(float interval, bool repeat, void (*callback)(void*), void *callbackArgs) {
  Timer timer;
	time(&timer.start);
	time(&timer.time);
  timer.interval = interval;
  timer.repeat = repeat;
  timer.callback = callback;
	timer.callbackArgs = callbackArgs;
  timer.paused = false;

  return timer;
}

void updateTimer(Timer *timer) {
  if (timer->paused) {
    return;
  }

	time(&timer->time);
  time_t elapsed = difftime(timer->time, timer->start);
  if (elapsed >= timer->interval) {
		time(&timer->start);
    timer->callback(timer->callbackArgs);
    if (!timer->repeat) {
      timer->paused = true;
    }
  }
}


