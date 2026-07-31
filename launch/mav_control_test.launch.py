from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.conditions import IfCondition
from launch.launch_description_sources import AnyLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.actions import TimerAction

# 总启动launch

def generate_launch_description():

    launch_args = [
        DeclareLaunchArgument("start_mavros", default_value="true"),
        
        DeclareLaunchArgument("mavros_fcu_url", default_value="/dev/ttyACM1:57600"),
        DeclareLaunchArgument(
            "mavros_gcs_url", default_value="udp://:14540@127.0.0.1:14557"
        ),
        DeclareLaunchArgument("mavros_fcu_protocol", default_value="v1.0"),
        DeclareLaunchArgument("mavros_namespace", default_value="mavros"),
        DeclareLaunchArgument("mavros_tgt_system", default_value="1"),
        DeclareLaunchArgument("mavros_tgt_component", default_value="1"),
    ]

    mavros_launch = IncludeLaunchDescription(
        AnyLaunchDescriptionSource(
            PathJoinSubstitution([FindPackageShare("mavros"), "launch", "px4.launch"])
        ),
        condition=IfCondition(LaunchConfiguration("start_mavros")),
        launch_arguments={
            "fcu_url": LaunchConfiguration("mavros_fcu_url"),
            "gcs_url": LaunchConfiguration("mavros_gcs_url"),
            "fcu_protocol": LaunchConfiguration("mavros_fcu_protocol"),
            "namespace": LaunchConfiguration("mavros_namespace"),
            "tgt_system": LaunchConfiguration("mavros_tgt_system"),
            "tgt_component": LaunchConfiguration("mavros_tgt_component"),
        }.items(),
    )

    mav_control_test_launch = IncludeLaunchDescription(
        AnyLaunchDescriptionSource(
            PathJoinSubstitution(
                [FindPackageShare("mav_control_test"), "launch", "mav_control_test.launch.py"]
            )
        )
    )

    return LaunchDescription(
        launch_args
        + [
            TimerAction(
                period=5.0,
                actions=[
                    mavros_launch,
                    mav_control_test_launch
                ],
            ),
        ]
    )
