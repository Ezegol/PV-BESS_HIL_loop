//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: BESS_converter_control_case.h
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
#ifndef BESS_converter_control_case_h_
#define BESS_converter_control_case_h_
#include <cmath>
#include "rtwtypes.h"
#include "BESS_converter_control_case_types.h"

// Class declaration for model BESS_converter_control_case
class BESS_converter_control_case final
{
  // public data and function members
 public:
  // Block states (default storage) for system '<Root>'
  struct DW_BESS_converter_control_cas_T {
    real_T DiscreteTransferFcn_states; // '<Root>/Discrete Transfer Fcn'
    real_T DiscreteTransferFcn1_states;// '<Root>/Discrete Transfer Fcn1'
  };

  // External inputs (root inport signals with default storage)
  struct ExtU_BESS_converter_control_c_T {
    real_T In1;                        // '<Root>/In1'
    real_T In2;                        // '<Root>/In2'
    real_T In3;                        // '<Root>/In3'
  };

  // External outputs (root outports fed by signals with default storage)
  struct ExtY_BESS_converter_control_c_T {
    real_T Out1;                       // '<Root>/Out1'
  };

  // Real-time Model Data Structure
  struct RT_MODEL_BESS_converter_contr_T {
    const char_T * volatile errorStatus;
    const char_T* getErrorStatus() const;
    void setErrorStatus(const char_T* const volatile aErrorStatus);
  };

  // Copy Constructor
  BESS_converter_control_case(BESS_converter_control_case const&) = delete;

  // Assignment Operator
  BESS_converter_control_case& operator= (BESS_converter_control_case const&) & =
    delete;

  // Move Constructor
  BESS_converter_control_case(BESS_converter_control_case &&) = delete;

  // Move Assignment Operator
  BESS_converter_control_case& operator= (BESS_converter_control_case &&) =
    delete;

  // Real-Time Model get method
  BESS_converter_control_case::RT_MODEL_BESS_converter_contr_T * getRTM();

  // Root inports set method
  void setExternalInputs(const ExtU_BESS_converter_control_c_T
    *pExtU_BESS_converter_control_c_T)
  {
    BESS_converter_control_case_U = *pExtU_BESS_converter_control_c_T;
  }

  // Root outports get method
  const ExtY_BESS_converter_control_c_T &getExternalOutputs() const
  {
    return BESS_converter_control_case_Y;
  }

  // model initialize function
  static void initialize();

  // model step function
  void step();

  // model terminate function
  static void terminate();

  // Constructor
  BESS_converter_control_case();

  // Destructor
  ~BESS_converter_control_case();

  // private data and function members
 private:
  // External inputs
  ExtU_BESS_converter_control_c_T BESS_converter_control_case_U;

  // External outputs
  ExtY_BESS_converter_control_c_T BESS_converter_control_case_Y;

  // Block states
  DW_BESS_converter_control_cas_T BESS_converter_control_case_DW;

  // Real-Time Model
  RT_MODEL_BESS_converter_contr_T BESS_converter_control_case_M;
};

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
//  '<Root>' : 'BESS_converter_control_case'

#endif                                 // BESS_converter_control_case_h_

//
// File trailer for generated code.
//
// [EOF]
//
