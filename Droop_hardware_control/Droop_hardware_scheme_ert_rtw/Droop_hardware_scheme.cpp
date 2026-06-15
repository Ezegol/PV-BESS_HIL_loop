//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Droop_hardware_scheme.cpp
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
#include "Droop_hardware_scheme.h"

// Model step function
void Droop_hardware_scheme::step()
{
  // (no output/update code required)
}

// Model initialize function
void Droop_hardware_scheme::initialize()
{
  // (no initialization code required)
}

// Model terminate function
void Droop_hardware_scheme::terminate()
{
  // (no terminate code required)
}

const char_T* Droop_hardware_scheme::RT_MODEL_Droop_hardware_schem_T::
  getErrorStatus() const
{
  return (errorStatus);
}

void Droop_hardware_scheme::RT_MODEL_Droop_hardware_schem_T::setErrorStatus(
  const char_T* const volatile aErrorStatus)
{
  (errorStatus = aErrorStatus);
}

// Constructor
Droop_hardware_scheme::Droop_hardware_scheme() :
  Droop_hardware_scheme_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
Droop_hardware_scheme::~Droop_hardware_scheme() = default;

// Real-Time Model get method
Droop_hardware_scheme::RT_MODEL_Droop_hardware_schem_T * Droop_hardware_scheme::
  getRTM()
{
  return (&Droop_hardware_scheme_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
