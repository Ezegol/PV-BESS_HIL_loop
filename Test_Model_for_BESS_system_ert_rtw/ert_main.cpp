//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: ert_main.cpp
//
// Code generated for Simulink model 'Test_Model_for_BESS_system'.
//
// Model version                  : 1.2
// Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
// C/C++ source code generated on : Wed Jan 14 12:17:37 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: Custom Processor->Custom
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include <stdio.h>
#include <stdlib.h>
#include "Test_Model_for_BESS_system.h"
#include "Test_Model_for_BESS_system_private.h"
#include "rtwtypes.h"
#include "limits.h"
#include "linuxinitialize.h"
#define UNUSED(x)                      x = x // This is an error checking algorithm for the data being defined. It is used to avoid compiler warnings about unused variables. By assigning the variable to itself, it indicates that the variable is intentionally unused in the code, and the compiler will not generate a warning for it. This is a common practice in C and C++ programming to suppress warnings for variables that are declared but not used in certain contexts, such as in callback functions or when implementing interfaces where some parameters are not needed.

static Test_Model_for_BESS_system Test_Model_for_BESS_system_Obj;// Instance of model class 
// This is the Simulink model object for the data.

// Working with C# based programming
// model = new SimulinkModel(); // This is the new object model for BESS
// model.initialize();
// model.step();
// model.terminate();

#define NAMELEN                        16


// This are known as thread functions but what are thread functions.

void exitFcn(int_T sig);
void *terminateTask(void *arg);
void *baseRateTask(void *arg);
void *subrateTask(void *arg);
void *schedulerTask(void *arg);
void *SOCB_RateCounterTask(void);
volatile boolean_T stopRequested = false;
volatile boolean_T runModel = true;
sem_t stopSem;
sem_t baserateTaskSem;
sem_t SOCB_RateSchedulerSem;
int_T SOCB_RateTriggerCounter[1] = { 0 };

pthread_t baseRateThread;
pthread_t schedulerThread;
pthread_t SOCB_RateSchedulerThread;
void *threadJoinStatus;
int_T terminatingmodel = 0;
int_T coreAffinityBaseRate;
int_T coreAffinity[0]; 

#define SOCB_RATE_TASK_WAITING         0
#define SOCB_RATE_TASK_READY           1
#define SOCB_RATE_TASK_RUNNING         2

uint16_T SOCB_RateTaskState[1] = { SOCB_RATE_TASK_WAITING };

uint16_T SOCB_DropOverranRate[1] = {
  0,
};

uint16_T SOCB_RateTimerEventCounter[1] = {
  1,
};

uint16_T SOCB_RateTimerEventCounterTrigVal[1] = {
  1,
};

void *SOCB_RateCounterFcn(void)
{
  SOCB_RateTriggerCounter[0]++;
  if ((SOCB_DropOverranRate[0]) && (SOCB_RateTaskState[0])) {
    SOCB_RateTriggerCounter[0]--;
  } else if (SOCB_RateTriggerCounter[0] > 2) {
    SOCB_RateTriggerCounter[0]--;
  }

  sem_post(&SOCB_RateSchedulerSem);
}

void *schedulerTask(void *arg)
{
  while (runModel) {
    sem_wait(&SOCB_RateSchedulerSem);
    if ((SOCB_RateTriggerCounter[0] > 0) && (SOCB_RateTaskState[0] !=
         SOCB_RATE_TASK_RUNNING)) {
      SOCB_RateTaskState[0] = SOCB_RATE_TASK_RUNNING;
      SOCB_RateTriggerCounter[0]--;
      sem_post(&baserateTaskSem);
    }
  }
}

void *baseRateTask(void *arg)
{
  runModel = (Test_Model_for_BESS_system_Obj.getRTM()->getErrorStatus() == (NULL))
    && !(Test_Model_for_BESS_system_Obj.getRTM()->getStopRequested());
  while (runModel) {
    sem_wait(&baserateTaskSem);
    Test_Model_for_BESS_system_Obj.step();

    // Get model outputs here
    stopRequested = !((Test_Model_for_BESS_system_Obj.getRTM()->getErrorStatus()
                       == (NULL)) && !(Test_Model_for_BESS_system_Obj.getRTM()
      ->getStopRequested()));
    runModel = !stopRequested;
    SOCB_RateTaskState[0] = SOCB_RATE_TASK_WAITING;
    sem_post(&SOCB_RateSchedulerSem);
  }

  runModel = 0;
  terminateTask(arg);
  pthread_exit((void *)0);
  return NULL;
}

void exitFcn(int_T sig)
{
  UNUSED(sig);
  Test_Model_for_BESS_system_Obj.getRTM()->setErrorStatus("stopping the model");
}

void *terminateTask(void *arg)
{
  UNUSED(arg);
  terminatingmodel = 1;

  {
    runModel = 0;
  }

  // Terminate model
  Test_Model_for_BESS_system_Obj.terminate();
  sem_post(&stopSem);
  return NULL;
}

int_T main(int_T argc, char_T **argv)
{
  UNUSED(argc);
  UNUSED(argv);
  coreAffinityBaseRate = 0;
  Test_Model_for_BESS_system_Obj.getRTM()->setErrorStatus(0);

  // Initialize model
  Test_Model_for_BESS_system_Obj.initialize();

  // Call RTOS Initialization function
  myRTOSInit(0.2, 0);

  // Wait for stop semaphore
  sem_wait(&stopSem);

#if (MW_NUMBER_TIMER_DRIVEN_TASKS > 0)

  {
    int_T i;
    for (i=0; i < MW_NUMBER_TIMER_DRIVEN_TASKS; i++) {
      CHECK_STATUS(sem_destroy(&timerTaskSem[i]), 0, "sem_destroy");
    }
  }

#endif

  CHECK_STATUS(sem_destroy(&SOCB_RateSchedulerSem), 0, "sem_destroy");
  return 0;
}

//
// File trailer for generated code.
//
// [EOF]
//
