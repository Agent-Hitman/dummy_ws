#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/state.hpp"
#include <pluginlib/class_list_macros.hpp>
#include <pigpio.h>
#include <algorithm>

using namespace hardware_interface;

class GpioHardware : public SystemInterface
{
public:
  CallbackReturn on_init(const HardwareInfo & info) override
  {
    if (SystemInterface::on_init(info) != CallbackReturn::SUCCESS)
      return CallbackReturn::ERROR;

    if (gpioInitialise() < 0) {
      RCLCPP_ERROR(rclcpp::get_logger("GpioHardware"), "pigpio init failed");
      return CallbackReturn::ERROR;
    }

    left_pwm_ = std::stoi(info_.hardware_parameters["left_pwm"]);
    left_dir_ = std::stoi(info_.hardware_parameters["left_dir"]);
    right_pwm_ = std::stoi(info_.hardware_parameters["right_pwm"]);
    right_dir_ = std::stoi(info_.hardware_parameters["right_dir"]);

    gpioSetMode(left_pwm_, PI_OUTPUT);
    gpioSetMode(left_dir_, PI_OUTPUT);
    gpioSetMode(right_pwm_, PI_OUTPUT);
    gpioSetMode(right_dir_, PI_OUTPUT);

    left_cmd_ = right_cmd_ = 0.0;
    left_vel_ = right_vel_ = 0.0;

    return CallbackReturn::SUCCESS;
  }

  std::vector<StateInterface> export_state_interfaces() override {
    std::vector<StateInterface> state_interfaces;
    state_interfaces.emplace_back("left_wheel", HW_IF_VELOCITY, &left_vel_);
    state_interfaces.emplace_back("right_wheel", HW_IF_VELOCITY, &right_vel_);
    return state_interfaces;
  }

  std::vector<CommandInterface> export_command_interfaces() override {
    std::vector<CommandInterface> command_interfaces;
    command_interfaces.emplace_back("left_wheel", HW_IF_VELOCITY, &left_cmd_);
    command_interfaces.emplace_back("right_wheel", HW_IF_VELOCITY, &right_cmd_);
    return command_interfaces;
  }


  hardware_interface::return_type read(
    const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/) override
  {
    left_vel_ = left_cmd_;
    right_vel_ = right_cmd_;
    return return_type::OK;
  }

  hardware_interface::return_type write(
    const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/) override
  {
    auto setMotor = [](int pwm, int dir, double vel){
      int pwm_val = std::clamp(int(std::abs(vel) * 255.0), 0, 255);
      gpioWrite(dir, vel >= 0 ? 1 : 0);
      gpioPWM(pwm, pwm_val);
    };

    // Both motors on left side share same PWM
    setMotor(left_pwm_, left_dir_, left_cmd_);
    // Both motors on right side share same PWM
    setMotor(right_pwm_, right_dir_, right_cmd_);

    return return_type::OK;
  }

private:
  int left_pwm_, left_dir_, right_pwm_, right_dir_;
  double left_cmd_, right_cmd_;
  double left_vel_, right_vel_;
};

PLUGINLIB_EXPORT_CLASS(GpioHardware, hardware_interface::SystemInterface)
