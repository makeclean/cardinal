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
 * Computes an element-wise reaction rate R = sum_g Sigma_g * phi_g
 * for a named reaction, using per-group cross sections from an MGXSLibrary
 * UserObject and per-group fluxes from coupled scalar AuxVariables
 * (e.g. the flux variables created by the MGXS action).
 */
class MGXSReactionRateAux : public AuxKernel
{
public:
  static InputParameters validParams();

  MGXSReactionRateAux(const InputParameters & parameters);

protected:
  virtual Real computeValue() override;

  /// Number of energy groups (sanity check against the flux variable count)
  unsigned int _num_groups;

  /// Group-wise cross section (from MGXSLibrary)
  std::vector<Real> _sigma;

  /// Per-group scalar flux variables
  std::vector<const VariableValue *> _fluxes;
};
