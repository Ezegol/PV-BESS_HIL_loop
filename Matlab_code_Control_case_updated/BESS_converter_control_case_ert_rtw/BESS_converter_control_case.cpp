//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: BESS_converter_control_case.cpp
//
// Code generated for Simulink model 'BESS_converter_control_case'.
//
// Model version                  : 1.4
// Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
// C/C++ source code generated on : Thu Jan 22 05:05:14 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM 7
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "BESS_converter_control_case.h"
#include "rtwtypes.h"

// Model step function
void BESS_converter_control_case::step()
{
  real_T denAccum;
  real_T denAccum_0;
  real_T numAccum;

  // DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn' incorporates:
  //   Inport: '<Root>/In1'
  //   Inport: '<Root>/In3'
  //   Sum: '<Root>/Sum1'

  denAccum = (BESS_converter_control_case_U.In1 -
              BESS_converter_control_case_U.In3) -
    (-BESS_converter_control_case_DW.DiscreteTransferFcn_states);

  // DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn1' incorporates:
  //   DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn'
  //   Inport: '<Root>/In2'
  //   Sum: '<Root>/Sum2'

  denAccum_0 = ((0.004502 * denAccum + -0.004498 *
                 BESS_converter_control_case_DW.DiscreteTransferFcn_states) -
                BESS_converter_control_case_U.In2) -
    (-BESS_converter_control_case_DW.DiscreteTransferFcn1_states);
  numAccum = 72.5 * denAccum_0 + 27.5 *
    BESS_converter_control_case_DW.DiscreteTransferFcn1_states;

  // Saturate: '<Root>/Saturation' incorporates:
  //   DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn1'

  if (numAccum > 0.9) {
    numAccum = 0.9;
  } else if (numAccum < 0.0) {
    numAccum = 0.0;
  }

  // Outport: '<Root>/Out1' incorporates:
  //   Gain: '<Root>/Gain3'
  //   Saturate: '<Root>/Saturation'

  BESS_converter_control_case_Y.Out1 = 0.1 * numAccum;

  // Update for DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn'
  BESS_converter_control_case_DW.DiscreteTransferFcn_states = denAccum;

  // Update for DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn1'
  BESS_converter_control_case_DW.DiscreteTransferFcn1_states = denAccum_0;
}

// Model initialize function
void BESS_converter_control_case::initialize()
{
  // (no initialization code required)
}

// Model terminate function
void BESS_converter_control_case::terminate()
{
  // (no terminate code required)
}

const char_T* BESS_converter_control_case::RT_MODEL_BESS_converter_contr_T::
  getErrorStatus() const
{
  return (errorStatus);
}

void BESS_converter_control_case::RT_MODEL_BESS_converter_contr_T::
  setErrorStatus(const char_T* const volatile aErrorStatus)
{
  (errorStatus = aErrorStatus);
}

// Constructor
BESS_converter_control_case::BESS_converter_control_case() :
  BESS_converter_control_case_U(),
  BESS_converter_control_case_Y(),
  BESS_converter_control_case_DW(),
  BESS_converter_control_case_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
BESS_converter_control_case::~BESS_converter_control_case() = default;

// Real-Time Model get method
BESS_converter_control_case::RT_MODEL_BESS_converter_contr_T
  * BESS_converter_control_case::getRTM()
{
  return (&BESS_converter_control_case_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
