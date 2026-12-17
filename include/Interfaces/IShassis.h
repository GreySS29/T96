#pragma once
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

enum class MovingDirection { Forward, Back, Right, Left };

class IChassis {
public:
    virtual ~IChassis() = default;

    void movement_const(MovingDirection direction) {
        std::scoped_lock lock(mutex_);
        if (emergency_stop_) return;
        set_direction(direction);
    }

    void movement_time_sec(MovingDirection direction, std::chrono::seconds duration) {
        movement_const(direction);
        std::this_thread::sleep_for(duration);  // мьютекс здесь свободен
        stop();
    }

    void stop() {
        std::scoped_lock lock(mutex_);
        stop_imp();
    }

    void set_emergency_stop(bool enabled) {
        std::scoped_lock lock(mutex_);
        emergency_stop_ = enabled;
        if (enabled) stop_imp();
    }

    bool is_emergency_stop() const { return emergency_stop_; }

protected:
    virtual void forward_imp() = 0;
    virtual void back_imp() = 0;
    virtual void left_imp() = 0;
    virtual void right_imp() = 0;
    virtual void stop_imp() = 0;

private:
    std::atomic<bool> emergency_stop_{false};
    std::mutex mutex_;

    void set_direction(MovingDirection direction) {
        switch (direction) {
        case MovingDirection::Forward: forward_imp(); break;
        case MovingDirection::Back:    back_imp();    break;
        case MovingDirection::Left:    left_imp();    break;
        case MovingDirection::Right:   right_imp();   break;
        default: std::cerr << "Wrong direction\n";    break;
        }
    }
};