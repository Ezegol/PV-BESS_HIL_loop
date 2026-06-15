//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Test_Model_for_BESS_system.h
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
#ifndef Test_Model_for_BESS_system_h_
#define Test_Model_for_BESS_system_h_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "Test_Model_for_BESS_system_types.h"
#include <string.h>
#include <stddef.h>
#ifndef ODE3_INTG
#define ODE3_INTG

// ODE3 Integration Data
struct ODE3_IntgData {
  real_T *y;                           // output
  real_T *f[3];                        // derivatives
};

#endif

// Class declaration for model Test_Model_for_BESS_system
class Test_Model_for_BESS_system
{
  // public data and function members
 public:
  // Block signals (default storage)
  struct B_Test_Model_for_BESS_system_T {
    real_T Sum1;                       // '<Root>/Sum1'
    real_T Sum2;                       // '<Root>/Sum2'
    real_T Gain3;                      // '<Root>/Gain3'
    real_T TransferFcn3;               // '<Root>/Transfer Fcn3'
  };

  // Continuous states (default storage)
  struct X_Test_Model_for_BESS_system_T {
    real_T TransferFcn1_CSTATE;        // '<Root>/Transfer Fcn1'
    real_T TransferFcn_CSTATE;         // '<Root>/Transfer Fcn'
    real_T TransferFcn2_CSTATE;        // '<Root>/Transfer Fcn2'
    real_T TransferFcn3_CSTATE;        // '<Root>/Transfer Fcn3'
  };

  // State derivatives (default storage)
  struct XDot_Test_Model_for_BESS_syst_T {
    real_T TransferFcn1_CSTATE;        // '<Root>/Transfer Fcn1'
    real_T TransferFcn_CSTATE;         // '<Root>/Transfer Fcn'
    real_T TransferFcn2_CSTATE;        // '<Root>/Transfer Fcn2'
    real_T TransferFcn3_CSTATE;        // '<Root>/Transfer Fcn3'
  };

  // State disabled
  struct XDis_Test_Model_for_BESS_syst_T {
    boolean_T TransferFcn1_CSTATE;     // '<Root>/Transfer Fcn1'
    boolean_T TransferFcn_CSTATE;      // '<Root>/Transfer Fcn'
    boolean_T TransferFcn2_CSTATE;     // '<Root>/Transfer Fcn2'
    boolean_T TransferFcn3_CSTATE;     // '<Root>/Transfer Fcn3'
  };

  // Real-time Model Data Structure
  using odeFSubArray = real_T[4];
  struct RT_MODEL_Test_Model_for_BESS__T {
    const char_T *errorStatus;
    RTWSolverInfo solverInfo;
    X_Test_Model_for_BESS_system_T *contStates;
    int_T *periodicContStateIndices;
    real_T *periodicContStateRanges;
    real_T *derivs;
    XDis_Test_Model_for_BESS_syst_T *contStateDisabled;
    boolean_T zCCacheNeedsReset;
    boolean_T derivCacheNeedsReset;
    boolean_T CTOutputIncnstWithState;
    real_T odeY[4];
    real_T odeF[3][4];
    ODE3_IntgData intgData;

    //
    //  Sizes:
    //  The following substructure contains sizes information
    //  for many of the model attributes such as inputs, outputs,
    //  dwork, sample times, etc.

    struct {
      int_T numContStates;
      int_T numPeriodicContStates;
      int_T numSampTimes;
    } Sizes;

    //
    //  Timing:
    //  The following substructure contains information regarding
    //  the timing information for the model.

    struct {
      uint32_T clockTick0;
      time_T stepSize0;
      uint32_T clockTick1;
      time_T tStart;
      SimTimeStep simTimeStep;
      boolean_T stopRequestedFlag;
      time_T *t;
      time_T tArray[2];
    } Timing;

    Test_Model_for_BESS_system::XDis_Test_Model_for_BESS_syst_T
      * getContStateDisabled() const;
    void setContStateDisabled(Test_Model_for_BESS_system::
      XDis_Test_Model_for_BESS_syst_T* aContStateDisabled);
    const char_T** getErrorStatusPtr();
    Test_Model_for_BESS_system::X_Test_Model_for_BESS_system_T* getContStates()
      const;
    void setContStates(Test_Model_for_BESS_system::
                       X_Test_Model_for_BESS_system_T* aContStates);
    boolean_T getStopRequested() const;
    void setStopRequested(boolean_T aStopRequested);
    ODE3_IntgData getIntgData() const;
    void setIntgData(ODE3_IntgData aIntgData);
    boolean_T getDerivCacheNeedsReset() const;
    void setDerivCacheNeedsReset(boolean_T aDerivCacheNeedsReset);
    const char_T* getErrorStatus() const;
    void setErrorStatus(const char_T* const aErrorStatus);
    boolean_T getContTimeOutputInconsistentWithStateAtMajorStepFlag() const;
    void setContTimeOutputInconsistentWithStateAtMajorStepFlag(boolean_T
      aContTimeOutputInconsistentWithStateAtMajorStepFlag);
    boolean_T isMajorTimeStep() const;
    const Test_Model_for_BESS_system::odeFSubArray* getOdeF() const;
    boolean_T isMinorTimeStep() const;
    const real_T* getOdeY() const;
    int_T* getPeriodicContStateIndices() const;
    void setPeriodicContStateIndices(int_T* aPeriodicContStateIndices);
    time_T* getTPtr() const;
    void setTPtr(time_T* aTPtr);
    real_T* getPeriodicContStateRanges() const;
    void setPeriodicContStateRanges(real_T* aPeriodicContStateRanges);
    boolean_T* getStopRequestedPtr();
    time_T** getTPtrPtr();
    time_T getTStart() const;
    boolean_T getZCCacheNeedsReset() const;
    void setZCCacheNeedsReset(boolean_T aZCCacheNeedsReset);
    real_T* getdX() const;
    void setdX(real_T* adX);
  };

  // Real-Time Model get method
  Test_Model_for_BESS_system::RT_MODEL_Test_Model_for_BESS__T * getRTM();

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  static void terminate();

  // Constructor
  Test_Model_for_BESS_system();

  // Destructor
  ~Test_Model_for_BESS_system();

  // private data and function members
 private:
  // Block signals
  B_Test_Model_for_BESS_system_T Test_Model_for_BESS_system_B;

  // Block continuous states
  X_Test_Model_for_BESS_system_T Test_Model_for_BESS_system_X;

  // Block Continuous state disabled vector
  XDis_Test_Model_for_BESS_syst_T Test_Model_for_BESS_system_XDis;

  // Global mass matrix

  // Continuous states update member function
  void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si );

  // Derivatives member function
  void Test_Model_for_BESS_system_derivatives();

  // Real-Time Model
  RT_MODEL_Test_Model_for_BESS__T Test_Model_for_BESS_system_M;
};

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<Root>/Scope1' : Unused code path elimination
//  Block '<Root>/Scope2' : Unused code path elimination


//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Use the MATLAB hilite_system command to trace the generated code back
//  to the model.  For example,
//
//  hilite_system('<S3>')    - opens system 3
//  hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 'Test_Model_for_BESS_system'

#endif                                 // Test_Model_for_BESS_system_h_

//
// File trailer for generated code.
//
// [EOF]
//
