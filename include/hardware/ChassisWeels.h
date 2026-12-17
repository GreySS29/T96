#pragma once 
#include "../Interfaces/IShassis.h"
#include "../Interfaces/IMotorPWM.h"
#include <memory>


class ChassisWheels : public IChassis {   
public:
    ChassisWheels(std::unique_ptr<IMotorPWM> left, std::unique_ptr<IMotorPWM> right)
        : m_left(std::move(left)), m_right(std::move(right)) {}

    ~ChassisWheels() override { stop(); }  

private:
    std::unique_ptr<IMotorPWM> m_left;
    std::unique_ptr<IMotorPWM> m_right;

    void forward_imp() override;
    void back_imp() override;
    void left_imp() override;
    void right_imp() override;
    void stop_imp() override;
};