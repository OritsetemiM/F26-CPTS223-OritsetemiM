#ifndef TIMER_H_
#define TIMER_H_

#include <chrono>

// Measures wall-clock time between Start() and Stop().
//
//   Timer timer;
//   timer.Start();
//   ... code to measure ...
//   timer.Stop();
//   double ms = timer.ElapsedMs();
class Timer {
 public:
  // Records the start time.
  void Start() { start_ = Clock::now(); }

  // Records the stop time.
  void Stop() { stop_ = Clock::now(); }

  // Returns the time between the last Start() and Stop(), in milliseconds.
  double ElapsedMs() const {
    return std::chrono::duration<double, std::milli>(stop_ - start_).count();
  }

 private:
  using Clock = std::chrono::steady_clock;
  Clock::time_point start_;
  Clock::time_point stop_;
};

#endif  // TIMER_H_
