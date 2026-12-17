export module timer;

import std;
import definitions;

namespace MoleDemo
{
    export class Timer;

    using clock_t = std::chrono::steady_clock;
    export using time_t = clock_t::time_point;

    using frame_t = std::uint_fast32_t;
    using mole_s = mole_def::seconds;
    using mole_ms = mole_def::milliseconds;
    using ms = std::chrono::milliseconds;
}

class MoleDemo::Timer
{
    const time_t initial_time;
    time_t last_time;
    time_t last_mark;
    mole_ms delta_time{};
    ms frameTime{};

    time_t endTime;
    frame_t frames_since_mark{};

    void update_frame_level_state();
    ms get_next_time_target() const;

public:
    Timer();
    Timer(const Timer&) = delete ("a single instance is allowed, move it instead");
    Timer(Timer&&) = default;
    ~Timer() = default;

    mole_ms GetDeltaTime() const;
    void SetFPS(std::uint_fast8_t fps)
	   pre<std::contracts::controls::enforced>(fps > 0 && "cannot set a non-0 fps value");
    void SetEndTime(mole_s mole_s);
    void set_mark();
    void WaitUntilNextFrame();
    mole_s GetTime() const;
    bool EndReached() const;
    mole_s get_total_time() const;
    frame_t get_frames_since_mark() const;
};
