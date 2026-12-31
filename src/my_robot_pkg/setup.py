from setuptools import find_packages, setup
from glob import glob

package_name = 'my_robot_pkg'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name + '/launch', 
            glob('launch/*.launch.py')),
    ],
    package_data={'': ['py.typed']},
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='sophia',
    maintainer_email='52214044+sunny-cq-wang@users.noreply.github.com',
    description='A collection of Python-based ROS 2 nodes for mobile robot development and experimentation.',
    license='MIT',
    extras_require={
        'test': [
            'pytest',
        ],
    },
    entry_points={
        'console_scripts': [
            'my_first_node = my_robot_pkg.my_first_node:main',
            'talker = my_robot_pkg.talker:main',
            'listener = my_robot_pkg.listener:main',
            'add_two_ints_server = my_robot_pkg.add_two_ints_server:main',
            'add_two_ints_client = my_robot_pkg.add_two_ints_client:main',
            'fibonacci_action_server = my_robot_pkg.fibonacci_action_server:main',
            'fibonacci_action_client = my_robot_pkg.fibonacci_action_client:main',
            'robot_controller = my_robot_pkg.robot_controller:main',
            'sensor_publisher = my_robot_pkg.sensor_publisher:main',
            'sensor_service_server = my_robot_pkg.sensor_service_server:main', 
            'scan_environment_server = my_robot_pkg.scan_environment_server:main',
            'executor_demo = my_robot_pkg.executor_demo:main',
        ],
    },
)
