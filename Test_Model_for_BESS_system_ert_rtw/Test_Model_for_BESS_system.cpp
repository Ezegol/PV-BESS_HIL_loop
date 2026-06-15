//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Test_Model_for_BESS_system.cpp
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
#include "Test_Model_for_BESS_system.h"
#include "rtwtypes.h"

//
// This function updates continuous states using the ODE3 fixed-step
// solver algorithm
//
void Test_Model_for_BESS_system::rt_ertODEUpdateContinuousStates(RTWSolverInfo
  *si )
{
  // Solver Matrices
  static const real_T rt_ODE3_A[3] = {
    1.0/2.0, 3.0/4.0, 1.0
  };

  static const real_T rt_ODE3_B[3][3] = {
    { 1.0/2.0, 0.0, 0.0 },

    { 0.0, 3.0/4.0, 0.0 },

    { 2.0/9.0, 1.0/3.0, 4.0/9.0 }
  };

  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE3_IntgData *id = static_cast<ODE3_IntgData *>(rtsiGetSolverData(si));
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T hB[3];
  int_T i;
  int_T nXc = 4;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  // Save the state values at time t in y, we'll use x as ynew.
  (void) memcpy(y, x,
                static_cast<uint_T>(nXc)*sizeof(real_T));

  // Assumes that rtsiSetT and ModelOutputs are up-to-date
  // f0 = f(t,y)
  rtsiSetdX(si, f0);
  Test_Model_for_BESS_system_derivatives();

  // f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*));
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  this->step();
  Test_Model_for_BESS_system_derivatives();

  // f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*));
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  this->step();
  Test_Model_for_BESS_system_derivatives();

  // tnew = t + hA(3);
  // ynew = y + f*hB(:,3);
  for (i = 0; i <= 2; i++) {
    hB[i] = h * rt_ODE3_B[2][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1] + f2[i]*hB[2]);
  }

  rtsiSetT(si, tnew);
  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

// Model step function
void Test_Model_for_BESS_system::step()
{
  real_T rtb_TransferFcn1;
  if ((&Test_Model_for_BESS_system_M)->isMajorTimeStep()) {
    // set solver stop time
    rtsiSetSolverStopTime(&(&Test_Model_for_BESS_system_M)->solverInfo,
                          (((&Test_Model_for_BESS_system_M)->Timing.clockTick0+1)*
      (&Test_Model_for_BESS_system_M)->Timing.stepSize0));
  }                                    // end MajorTimeStep

  // Update absolute time of base rate at minor time step
  if ((&Test_Model_for_BESS_system_M)->isMinorTimeStep()) {
    (&Test_Model_for_BESS_system_M)->Timing.t[0] = rtsiGetT
      (&(&Test_Model_for_BESS_system_M)->solverInfo);
  }

  // TransferFcn: '<Root>/Transfer Fcn1'
  rtb_TransferFcn1 = 22222.222222222223 *
    Test_Model_for_BESS_system_X.TransferFcn1_CSTATE;

  // Sum: '<Root>/Sum1' incorporates:
  //   Constant: '<Root>/Constant'
  //   Gain: '<Root>/Gain4'

  Test_Model_for_BESS_system_B.Sum1 = 10.0 - 0.1 * rtb_TransferFcn1;

  // Sum: '<Root>/Sum2' incorporates:
  //   Gain: '<Root>/Gain2'
  //   TransferFcn: '<Root>/Transfer Fcn'

  Test_Model_for_BESS_system_B.Sum2 = (0.045 *
    Test_Model_for_BESS_system_X.TransferFcn_CSTATE + 0.0045 *
    Test_Model_for_BESS_system_B.Sum1) - 0.01 * rtb_TransferFcn1;

  // TransferFcn: '<Root>/Transfer Fcn2'
  rtb_TransferFcn1 = 1.0E+6 * Test_Model_for_BESS_system_X.TransferFcn2_CSTATE +
    22.5 * Test_Model_for_BESS_system_B.Sum2;

  // Saturate: '<Root>/Saturation'
  if (rtb_TransferFcn1 > 0.9) {
    rtb_TransferFcn1 = 0.9;
  } else if (rtb_TransferFcn1 < 0.0) {
    rtb_TransferFcn1 = 0.0;
  }

  // Gain: '<Root>/Gain3' incorporates:
  //   Saturate: '<Root>/Saturation'

  Test_Model_for_BESS_system_B.Gain3 = 0.1 * rtb_TransferFcn1;

  // TransferFcn: '<Root>/Transfer Fcn3'
  Test_Model_for_BESS_system_B.TransferFcn3 = 44.444444444444443 *
    Test_Model_for_BESS_system_X.TransferFcn3_CSTATE;
  if ((&Test_Model_for_BESS_system_M)->isMajorTimeStep()) {
    rt_ertODEUpdateContinuousStates(&(&Test_Model_for_BESS_system_M)->solverInfo);

    // Update absolute time for base rate
    // The "clockTick0" counts the number of times the code of this task has
    //  been executed. The absolute time is the multiplication of "clockTick0"
    //  and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
    //  overflow during the application lifespan selected.

    ++(&Test_Model_for_BESS_system_M)->Timing.clockTick0;
    (&Test_Model_for_BESS_system_M)->Timing.t[0] = rtsiGetSolverStopTime
      (&(&Test_Model_for_BESS_system_M)->solverInfo);

    {
      // Update absolute timer for sample time: [0.2s, 0.0s]
      // The "clockTick1" counts the number of times the code of this task has
      //  been executed. The resolution of this integer timer is 0.2, which is the step size
      //  of the task. Size of "clockTick1" ensures timer will not overflow during the
      //  application lifespan selected.

      (&Test_Model_for_BESS_system_M)->Timing.clockTick1++;
    }
  }                                    // end MajorTimeStep
}

// Derivatives for root system: '<Root>'
void Test_Model_for_BESS_system::Test_Model_for_BESS_system_derivatives()
{
  Test_Model_for_BESS_system::XDot_Test_Model_for_BESS_syst_T *_rtXdot;
  _rtXdot = ((XDot_Test_Model_for_BESS_syst_T *) (&Test_Model_for_BESS_system_M
             )->derivs);

  // Derivatives for TransferFcn: '<Root>/Transfer Fcn1'
  _rtXdot->TransferFcn1_CSTATE = -0.0 *
    Test_Model_for_BESS_system_X.TransferFcn1_CSTATE;
  _rtXdot->TransferFcn1_CSTATE += Test_Model_for_BESS_system_B.TransferFcn3;

  // Derivatives for TransferFcn: '<Root>/Transfer Fcn'
  _rtXdot->TransferFcn_CSTATE = -0.0 *
    Test_Model_for_BESS_system_X.TransferFcn_CSTATE;
  _rtXdot->TransferFcn_CSTATE += Test_Model_for_BESS_system_B.Sum1;

  // Derivatives for TransferFcn: '<Root>/Transfer Fcn2'
  _rtXdot->TransferFcn2_CSTATE = -0.0 *
    Test_Model_for_BESS_system_X.TransferFcn2_CSTATE;
  _rtXdot->TransferFcn2_CSTATE += Test_Model_for_BESS_system_B.Sum2;

  // Derivatives for TransferFcn: '<Root>/Transfer Fcn3'
  _rtXdot->TransferFcn3_CSTATE = -444.44444444444446 *
    Test_Model_for_BESS_system_X.TransferFcn3_CSTATE;
  _rtXdot->TransferFcn3_CSTATE += Test_Model_for_BESS_system_B.Gain3;
}

// Model initialize function
void Test_Model_for_BESS_system::initialize()
{
  // Registration code
  {
    // Setup solver object
    rtsiSetSimTimeStepPtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
                          &(&Test_Model_for_BESS_system_M)->Timing.simTimeStep);
    rtsiSetTPtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
                (&Test_Model_for_BESS_system_M)->getTPtrPtr());
    rtsiSetStepSizePtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
                       &(&Test_Model_for_BESS_system_M)->Timing.stepSize0);
    rtsiSetdXPtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
                 &(&Test_Model_for_BESS_system_M)->derivs);
    rtsiSetContStatesPtr(&(&Test_Model_for_BESS_system_M)->solverInfo, (real_T **)
                         &(&Test_Model_for_BESS_system_M)->contStates);
    rtsiSetNumContStatesPtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
      &(&Test_Model_for_BESS_system_M)->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
      &(&Test_Model_for_BESS_system_M)->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&(&Test_Model_for_BESS_system_M)
      ->solverInfo, &(&Test_Model_for_BESS_system_M)->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&(&Test_Model_for_BESS_system_M)
      ->solverInfo, &(&Test_Model_for_BESS_system_M)->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
      (boolean_T**) &(&Test_Model_for_BESS_system_M)->contStateDisabled);
    rtsiSetErrorStatusPtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
                          (&Test_Model_for_BESS_system_M)->getErrorStatusPtr());
    rtsiSetRTModelPtr(&(&Test_Model_for_BESS_system_M)->solverInfo,
                      (&Test_Model_for_BESS_system_M));
  }

  rtsiSetSimTimeStep(&(&Test_Model_for_BESS_system_M)->solverInfo,
                     MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&(&Test_Model_for_BESS_system_M)
    ->solverInfo, false);
  rtsiSetIsContModeFrozen(&(&Test_Model_for_BESS_system_M)->solverInfo, false);
  (&Test_Model_for_BESS_system_M)->intgData.y = (&Test_Model_for_BESS_system_M
    )->odeY;
  (&Test_Model_for_BESS_system_M)->intgData.f[0] =
    (&Test_Model_for_BESS_system_M)->odeF[0];
  (&Test_Model_for_BESS_system_M)->intgData.f[1] =
    (&Test_Model_for_BESS_system_M)->odeF[1];
  (&Test_Model_for_BESS_system_M)->intgData.f[2] =
    (&Test_Model_for_BESS_system_M)->odeF[2];
  (&Test_Model_for_BESS_system_M)->contStates = ((X_Test_Model_for_BESS_system_T
    *) &Test_Model_for_BESS_system_X);
  (&Test_Model_for_BESS_system_M)->contStateDisabled =
    ((XDis_Test_Model_for_BESS_syst_T *) &Test_Model_for_BESS_system_XDis);
  (&Test_Model_for_BESS_system_M)->Timing.tStart = (0.0);
  rtsiSetSolverData(&(&Test_Model_for_BESS_system_M)->solverInfo, static_cast<
                    void *>(&(&Test_Model_for_BESS_system_M)->intgData));
  rtsiSetSolverName(&(&Test_Model_for_BESS_system_M)->solverInfo,"ode3");
  (&Test_Model_for_BESS_system_M)->setTPtr(&(&Test_Model_for_BESS_system_M)
    ->Timing.tArray[0]);
  (&Test_Model_for_BESS_system_M)->Timing.stepSize0 = 0.2;

  // InitializeConditions for TransferFcn: '<Root>/Transfer Fcn1'
  Test_Model_for_BESS_system_X.TransferFcn1_CSTATE = 0.0;

  // InitializeConditions for TransferFcn: '<Root>/Transfer Fcn'
  Test_Model_for_BESS_system_X.TransferFcn_CSTATE = 0.0;

  // InitializeConditions for TransferFcn: '<Root>/Transfer Fcn2'
  Test_Model_for_BESS_system_X.TransferFcn2_CSTATE = 0.0;

  // InitializeConditions for TransferFcn: '<Root>/Transfer Fcn3'
  Test_Model_for_BESS_system_X.TransferFcn3_CSTATE = 0.0;
}

// Model terminate function
void Test_Model_for_BESS_system::terminate()
{
  // (no terminate code required)
}

Test_Model_for_BESS_system::XDis_Test_Model_for_BESS_syst_T
  * Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getContStateDisabled() const
{
  return contStateDisabled;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  setContStateDisabled(Test_Model_for_BESS_system::
  XDis_Test_Model_for_BESS_syst_T* aContStateDisabled)
{
  contStateDisabled = aContStateDisabled;
}

const char_T** Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getErrorStatusPtr()
{
  return &errorStatus;
}

Test_Model_for_BESS_system::X_Test_Model_for_BESS_system_T
  * Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::getContStates()
  const
{
  return contStates;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::setContStates
  (Test_Model_for_BESS_system::X_Test_Model_for_BESS_system_T* aContStates)
{
  contStates = aContStates;
}

boolean_T Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getStopRequested() const
{
  return (Timing.stopRequestedFlag);
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  setStopRequested(boolean_T aStopRequested)
{
  (Timing.stopRequestedFlag = aStopRequested);
}

ODE3_IntgData Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getIntgData() const
{
  return intgData;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::setIntgData
  (ODE3_IntgData aIntgData)
{
  intgData = aIntgData;
}

boolean_T Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getDerivCacheNeedsReset() const
{
  return derivCacheNeedsReset;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  setDerivCacheNeedsReset(boolean_T aDerivCacheNeedsReset)
{
  derivCacheNeedsReset = aDerivCacheNeedsReset;
}

const char_T* Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getErrorStatus() const
{
  return (errorStatus);
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::setErrorStatus
  (const char_T* const aErrorStatus)
{
  (errorStatus = aErrorStatus);
}

boolean_T Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getContTimeOutputInconsistentWithStateAtMajorStepFlag() const
{
  return CTOutputIncnstWithState;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  setContTimeOutputInconsistentWithStateAtMajorStepFlag(boolean_T
  aContTimeOutputInconsistentWithStateAtMajorStepFlag)
{
  CTOutputIncnstWithState = aContTimeOutputInconsistentWithStateAtMajorStepFlag;
}

boolean_T Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  isMajorTimeStep() const
{
  return ((Timing.simTimeStep) == MAJOR_TIME_STEP);
}

const Test_Model_for_BESS_system::odeFSubArray* Test_Model_for_BESS_system::
  RT_MODEL_Test_Model_for_BESS__T::getOdeF() const
{
  return odeF;
}

boolean_T Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  isMinorTimeStep() const
{
  return ((Timing.simTimeStep) == MINOR_TIME_STEP);
}

const real_T* Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getOdeY() const
{
  return odeY;
}

int_T* Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getPeriodicContStateIndices() const
{
  return periodicContStateIndices;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  setPeriodicContStateIndices(int_T* aPeriodicContStateIndices)
{
  periodicContStateIndices = aPeriodicContStateIndices;
}

time_T* Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::getTPtr()
  const
{
  return (Timing.t);
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::setTPtr(time_T*
  aTPtr)
{
  (Timing.t = aTPtr);
}

real_T* Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getPeriodicContStateRanges() const
{
  return periodicContStateRanges;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  setPeriodicContStateRanges(real_T* aPeriodicContStateRanges)
{
  periodicContStateRanges = aPeriodicContStateRanges;
}

boolean_T* Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getStopRequestedPtr()
{
  return (&(Timing.stopRequestedFlag));
}

time_T** Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::getTPtrPtr
  ()
{
  return &(Timing.t);
}

time_T Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::getTStart()
  const
{
  return (Timing.tStart);
}

boolean_T Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  getZCCacheNeedsReset() const
{
  return zCCacheNeedsReset;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::
  setZCCacheNeedsReset(boolean_T aZCCacheNeedsReset)
{
  zCCacheNeedsReset = aZCCacheNeedsReset;
}

real_T* Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::getdX()
  const
{
  return derivs;
}

void Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T::setdX(real_T
  * adX)
{
  derivs = adX;
}

// Constructor
Test_Model_for_BESS_system::Test_Model_for_BESS_system() :
  Test_Model_for_BESS_system_B(),
  Test_Model_for_BESS_system_X(),
  Test_Model_for_BESS_system_XDis(),
  Test_Model_for_BESS_system_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
Test_Model_for_BESS_system::~Test_Model_for_BESS_system()
{
  // Currently there is no destructor body generated.
}

// Real-Time Model get method
Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T
  * Test_Model_for_BESS_system::getRTM()
{
  return (&Test_Model_for_BESS_system_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
