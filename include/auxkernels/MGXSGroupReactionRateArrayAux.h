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
 * Array-variable analogue of MGXSReactionRateAux: computes the per-group
 * reaction rates R_g = Sigma_g * phi_g into a single array AuxVariable
 * with one component per energy group.
 */
class MGXSGroupReactionRateArrayAux : public ArrayAuxKernel
{
public:
  static InputParameters validParams();

  MGXSGroupReactionRateArrayAux(const InputParameters & parameters);

protected:
  virtual void compute() override;
  virtual RealEigenVector computeValue() override final { mooseError("unused"); }

  /// Number of energy groups
  const unsigned int _num_groups;

  /// Group-wise cross section (from MGXSLibrary)
  std::vector<Real> _sigma;

  /// Per-group scalar flux variables
  const std::vector<const VariableValue *> _fluxes;
};
