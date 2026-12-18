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
 * Array-variable access to a group-wise MGXS dataset: fills an array
 * AuxVariable with the per-group cross sections of a named reaction, so that
 * the same values can be combined with e.g. ArrayParsedAux or multiplied by
 * a flux array variable.
 */
class MGXSGroupSigmaArrayAux : public ArrayAuxKernel
{
public:
  static InputParameters validParams();

  MGXSGroupSigmaArrayAux(const InputParameters & parameters);

protected:
  virtual void compute() override;
  virtual RealEigenVector computeValue() override final { mooseError("unused"); }

  /// Group-wise cross section (from MGXSLibrary)
  std::vector<Real> _sigma;
};
