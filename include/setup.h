/**
 * Contains all physical objects that the code will interact with
 */

#define IMU

extern pros::MotorGroup left_motors;
extern pros::MotorGroup right_motors;

extern pros::MotorGroup cascade;
#define CASCADEMAXROTATION 300000
#define CASCADEROTATIONMARGIN 200
extern pros::Rotation cascadeRotation;
extern pros::adi::Button cascadeZero;
//TODO set this in initialize
enum _CascadeState {
    ZEROING = -1,
    NOTZEROED = 0,
    ZEROED = 1
};
extern std::atomic<_CascadeState> cascadeState;
extern pros::Task zeroCascade();

extern pros::Motor claw;
extern bool clawClosed;
extern int clawPositions[2];

#ifdef IMU
extern pros::Imu imu;
#else
extern pros::Rotation chassisL;
extern pros::Rotation chassisR;
#endif