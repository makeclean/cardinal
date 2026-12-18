/********************************************************************/
/*                  SOFTWARE COPYRIGHT NOTIFICATION                 */
/*                             Cardinal                             */
/*                                                                  */
/*                  (c) 2021 UChicago Argonne, LLC                  */
/*                        ALL RIGHTS RESERVED                       */
/********************************************************************/

#ifdef ENABLE_OPENMC_COUPLING

#include "MGXSGroupReactionRateArrayAux.h"

#include "MGXSLibrary.h"

registerMooseObject("CardinalApp", MGXSGroupReactionRateArrayAux);

InputParameters
MGXSGroupReactionRateArrayAux::validParams()
{
  InputParameters params = ArrayAuxKernel::validParams();
  params.addClassDescription(
      "Computes per-group reaction rates R_g = Sigma_g * phi_g into an array "
      "AuxVariable with one component per energy group.");
  params.addRequiredParam<UserObjectName>(
      "mgxs_library", "The MGXSLibrary UserObject containing the cross sections.");
  params.addRequiredParam<std::string>("reaction", "The reaction / dataset name to use.");
  params.addRequiredCoupledVar("fluxes", "The per-group scalar flux variables.");
  params.addParam<std::string>("xsdata_name", "", "Name of the xsdata dataset within the library.");
  return params;
}

MGXSGroupReactionRateArrayAux::MGXSGroupReactionRateArrayAux(const InputParameters & parameters)
  : ArrayAuxKernel(parameters),
    _num_groups(getUserObject<MGXSLibrary>("mgxs_library").numGroups()),
    _fluxes(coupledAllDofValues("fluxes"))
{
  const MGXSLibrary & mgxs = getUserObject<MGXSLibrary>("mgxs_library");
  if (coupledComponents("fluxes") != _num_groups)
    paramError("fluxes",
               "The number of coupled flux variables must equal the number of energy "
               "groups in the MGXSLibrary.");

  if (_var.count() != _num_groups)
    paramError("variable", "The array variable must have ", _num_groups, " components.");

  std::string xsdata = getParam<std::string>("xsdata_name");
  if (xsdata.empty())
  {
    if (mgxs.xsdataNames().size() != 1)
      paramError("xsdata_name", "Please specify 'xsdata_name' (library has multiple datasets).");
    xsdata = mgxs.xsdataNames()[0];
  }

  _sigma = mgxs.dataset(xsdata, getParam<std::string>("reaction"));
}

void
MGXSGroupReactionRateArrayAux::compute()
{
  const auto n_shapes = _var.numberOfDofs() / _var.count();
  _local_sol.resize(n_shapes);
  for (decltype(_var.count()) i = 0; i < n_shapes; ++i)
  {
    _local_sol(i).resize(_var.count());
    for (decltype(_var.count()) g = 0; g < _var.count(); ++g)
      _local_sol(i)(g) = _sigma[g] * (*_fluxes[g])[i];
  }
  _var.setDofValues(_local_sol);
}

#endif
