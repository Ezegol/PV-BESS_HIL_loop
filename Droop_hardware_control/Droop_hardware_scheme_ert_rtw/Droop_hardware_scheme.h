//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Droop_hardware_scheme.h
//
// Code generated for Simulink model 'Droop_hardware_scheme'.
//
// Model version                  : 1.2
// Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
// C/C++ source code generated on : Mon Jan 26 02:24:54 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Windows64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef Droop_hardware_scheme_h_
#define Droop_hardware_scheme_h_
#include <cmath>
#include "rtwtypes.h"
#include "Droop_hardware_scheme_types.h"

// Class declaration for model Droop_hardware_scheme
class Droop_hardware_scheme final
{
  // public data and function members
 public:
  // Real-time Model Data Structure
  struct RT_MODEL_Droop_hardware_schem_T {
    const char_T * volatile errorStatus;
    const char_T* getErrorStatus() const;
    void setErrorStatus(const char_T* const volatile aErrorStatus);
  };

  // Copy Constructor
  Droop_hardware_scheme(Droop_hardware_scheme const&) = delete;

  // Assignment Operator
  Droop_hardware_scheme& operator= (Droop_hardware_scheme const&) & = delete;

  // Move Constructor
  Droop_hardware_scheme(Droop_hardware_scheme &&) = delete;

  // Move Assignment Operator
  Droop_hardware_scheme& operator= (Droop_hardware_scheme &&) = delete;

  // Real-Time Model get method
  Droop_hardware_scheme::RT_MODEL_Droop_hardware_schem_T * getRTM();

  // model initialize function
  static void initialize();

  // model step function
  static void step();

  // model terminate function
  static void terminate();

  // Constructor
  Droop_hardware_scheme();

  // Destructor
  ~Droop_hardware_scheme();

  // private data and function members
 private:
  // Real-Time Model
  RT_MODEL_Droop_hardware_schem_T Droop_hardware_scheme_M;
};

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<Root>/Constant2' : Unused code path elimination
//  Block '<Root>/Constant3' : Unused code path elimination
//  Block '<Root>/Constant4' : Unused code path elimination
//  Block '<Root>/Constant5' : Unused code path elimination
//  Block '<Root>/Discrete Transfer Fcn' : Unused code path elimination
//  Block '<Root>/Discrete Transfer Fcn1' : Unused code path elimination
//  Block '<Root>/Discrete Transfer Fcn2' : Unused code path elimination
//  Block '<Root>/Gain1' : Unused code path elimination
//  Block '<Root>/Gain5' : Unused code path elimination
//  Block '<Root>/Gain6' : Unused code path elimination
//  Block '<Root>/Gain7' : Unused code path elimination
//  Block '<S1>/Complex to Real-Imag' : Unused code path elimination
//  Block '<S1>/K' : Unused code path elimination
//  Block '<S1>/Math Function' : Unused code path elimination
//  Block '<S1>/Product2' : Unused code path elimination
//  Block '<S1>/Sum3' : Unused code path elimination
//  Block '<Root>/Scope' : Unused code path elimination
//  Block '<Root>/Scope10' : Unused code path elimination
//  Block '<Root>/Scope4' : Unused code path elimination
//  Block '<Root>/Scope5' : Unused code path elimination
//  Block '<Root>/Scope6' : Unused code path elimination
//  Block '<Root>/Scope8' : Unused code path elimination
//  Block '<Root>/Scope9' : Unused code path elimination
//  Block '<Root>/Sum3' : Unused code path elimination
//  Block '<Root>/Sum4' : Unused code path elimination
//  Block '<Root>/Sum5' : Unused code path elimination
//  Block '<Root>/Sum6' : Unused code path elimination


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
//  '<Root>' : 'Droop_hardware_scheme'
//  '<S1>'   : 'Droop_hardware_scheme/Power (3ph, Phasor)'

#endif                                 // Droop_hardware_scheme_h_

//
// File trailer for generated code.
//
// [EOF]
//
