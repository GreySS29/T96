#pragma once

#include "Motor_25m_9v.h"
#include "../Interfaces/IMotorDriver_PWM.h"
#include "SoftPwm.h"
#include <gpiod.hpp>
#include <algorithm>
#include <stdexcept>
#include <string>

class MD_TB12 final : public IMotorDriver_PWM
{
public:
    enum class Motor { Left, Right };

    MD_TB12(gpiod::line::offset right_p1, gpiod::line::offset right_p2,
            gpiod::line::offset left_p1,  gpiod::line::offset left_p2,
            gpiod::line::offset pwm_1,    gpiod::line::offset pwm_2,
            gpiod::line::offset stby,
            const std::string& chip_path)
        : pins_{validated({right_p1, right_p2, left_p1, left_p2, pwm_1, pwm_2, stby})},
          left_m_{left_p1, left_p2},
          right_m_{right_p1, right_p2},
          stby_{stby},
          chip_{chip_path},
          request_{chip_.prepare_request()
              .set_consumer("Motor_driver_TB12")
              .add_line_settings(
                  gpiod::line::offsets{right_p1, right_p2, left_p1, left_p2, stby},
                  gpiod::line_settings()
                      .set_direction(gpiod::line::direction::OUTPUT)
                      .set_output_value(gpiod::line::value::INACTIVE))
              .do_request()},
          pwm_left_{pwm_1, chip_path, 200 ,get_pwm_coef()},
          pwm_right_{pwm_2, chip_path, 200 ,get_pwm_coef()}
    {}

    MD_TB12(const MD_TB12&) = delete;
    MD_TB12& operator=(const MD_TB12&) = delete;


    MotorState get_state(Motor s) const noexcept{return s == Motor::Left ? left_state_ : right_state_;}

    void set_speed (float s) override {set_speed(Motor motor, s);}
    void set_speed (Motor motor, float s);
    void set_state (Motor motor, MotorState new_state) override;
    void brake() override;
    void coast() override;
    short get_IN_voltage() const override {return In_voltage_;}
    float get_pwm_coef() const;


private:
    static gpiod::line::offsets validated(gpiod::line::offsets p);
    
    gpiod::line::offsets pins_;
    Motor_25m_9v         left_m_;
    Motor_25m_9v         right_m_;
    gpiod::line::offset  stby_;
    gpiod::chip          chip_;
    gpiod::line_request  request_;
    SoftPwm              pwm_left_;
    SoftPwm              pwm_right_;
    MotorState           left_state_  = MotorState::Inactive;
    MotorState           right_state_ = MotorState::Inactive;
    static constexpr short In_voltage_ = 12;
};