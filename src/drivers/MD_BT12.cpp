#include "../../include/drivers/MD_TB12.h"

float MD_TB12::get_pwm_coef() const 
{
        const float ratio = static_cast<float>(left_m_.get_voltage()) / get_IN_voltage();
        return std::clamp(ratio - 0.01f, 0.0f, 1.0f);
}


static gpiod::line::offsets MD_TB12::validated(gpiod::line::offsets p)
{
    std::sort(p.begin(), p.end());
    if (std::adjacent_find(p.begin(), p.end()) != p.end())
        throw std::invalid_argument("pins are identical");
    return p;
}

void MD_TB12::set_state(Motor motor, MotorState new_state)
{
    switch (new_state) {
    case MotorState::ActiveUp:   write_pins(V::ACTIVE,   V::INACTIVE); break; 
    case MotorState::Inactive:   write_pins(V::INACTIVE, V::INACTIVE); break;
    case MotorState::ActiveBack: write_pins(V::INACTIVE, V::ACTIVE);   break;
    case MotorState::Brake:      write_pins(V::ACTIVE,   V::ACTIVE); break;
    default: throw std::invalid_argument("Invalid motor state");
    }
    (motor == Motor::Left ? left_state_ : right_state_) = new_state;
}

void MD_TB12::set_speed(Motor motor, float s)
{
    s = std::clamp(s, -1.0f, 1.0f);  

    if (s > 0)      set_state(motor, MotorState::ActiveUp);
    else if (s < 0) set_state(motor, MotorState::ActiveBack);
    else            set_state(motor, MotorState::Inactive);

    (motor == Motor::Left ? pwm_left_ : pwm_right_).set_duty(std::fabs(s));  
    (motor == Motor::Left ? left_state_ : right_state_) = MotorState::SpeedMode;
}