/********************************************************************/
/*                  SOFTWARE COPYRIGHT NOTIFICATION                 */
/*                             Cardinal                             */
/*                                                                  */
/*                  (c) 2021 UChicago Argonne, LLC                  */
/*                        ALL RIGHTS RESERVED                       */
/********************************************************************/

#pragma once

#include "AuxKernel.h"

class MGXSLibrary;

/**
 * Computes an element-wise one-group (flux-weighted) cross section
 * Sigma_1g = ( sum_g Sigma_g * phi_g ) / ( sum_g phi_g )
 * for a named reaction, using per-group cross sections from an MGXSLibrary
 * UserObject and per-group fluxes from coupled scalar AuxVariables.
 *
 * This is the quantity one would use for sensitivity coefficients of a
 * one-group model.
 */
class MGXSOneGroupSigmaAux : public AuxKernel
{
public:
  static InputParameters validParams();

  MGXSOneGroupSigmaAux(const InputParameters & parameters);

protected:
  virtual Real computeValue() override;

  /// Group-wise cross section (from MGXSLibrary)
  std::vector<Real> _sigma;

  /// Per-group scalar flux variables
  std::vector<const VariableValue *> _fluxes;
};
