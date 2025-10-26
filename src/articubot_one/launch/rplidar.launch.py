import os
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():

    return LaunchDescription([

        Node(
            package='ydlidar_ros2_driver',
            executable='ydlidar_ros2_driver_node',
            name='ydlidar_driver',
            output='screen',
            parameters=[{
                'port': '/dev/ttyUSB0',
                'frame_id': 'laser_frame',
                'ignore_array': '',
                'baudrate': 115200,
                'lidar_type': 1,        # 1 for YDLIDAR X2 / G2
                'device_type': 0,
                'sample_rate': 3,       # typical for X2
                'abnormal_check_count': 4,
                'resolution_fixed': True,
                'inverted' : False,
                'auto_reconnect': True,
                'reversion': False,
                'isSingleChannel' : True,
                'intensity_bit' : 0,
                'support_motor_dtr' : True,
                'angle_max': 180.0,
                'angle_min': -180.0,
                'range_max': 12.0,
                'range_min': 0.1,
                'frequency': 10.0,
                'invalid_range_is_inf' : False,
                'debug' : False
            }]
        )
    ])