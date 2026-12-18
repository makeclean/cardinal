/********************************************************************/
/*                  SOFTWARE COPYRIGHT NOTIFICATION                 */
/*                             Cardinal                             */
/*                                                                  */
/*                  (c) 2021 UChicago Argonne, LLC                  */
/*                        ALL RIGHTS RESERVED                       */
/********************************************************************/

#ifdef ENABLE_OPENMC_COUPLING

#include "MGXSGroupSigmaArrayAux.h"

#include "MGXSLibrary.h"

registerMooseObject("CardinalApp", MGXSGroupSigmaArrayAux);

InputParameters
MGXSGroupSigmaArrayAux::validParams()
{
  InputParameters params = ArrayAuxKernel::validParams();
  params.addClassDescription(
      "Copies a group-wise cross section (or other per-group dataset) from "
      "an MGXSLibrary UserObject into an array AuxVariable with one "
      "component per energy group.");
  params.addRequiredParam<UserObjectName>(
      "mgxs_library", "The MGXSLibrary UserObject containing the cross sections.");
  params.addRequiredParam<std::string>("reaction", "The reaction / dataset name to use.");
  params.addParam<std::string>("xsdata_name", "", "Name of the xsdata dataset within the library.");
  return params;
}

MGXSGroupSigmaArrayAux::MGXSGroupSigmaArrayAux(const InputParameters & parameters)
  : ArrayAuxKernel(parameters)
{
  const MGXSLibrary & mgxs = getUserObject<MGXSLibrary>("mgxs_library");

  if (_var.count() != mgxs.numGroups())
    paramError("variable", "The array variable must have ", mgxs.numGroups(), " components.");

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
MGXSGroupSigmaArrayAux::compute()
{
  const auto n_shapes = _var.numberOfDofs() / _var.count();
  _local_sol.resize(n_shapes);
  for (decltype(_var.count()) i = 0; i < n_shapes; ++i)
  {
    _local_sol(i).resize(_var.count());
    for (decltype(_var.count()) g = 0; g < _var.count(); ++g)
      _local_sol(i)(g) = _sigma[g];
  }
  _var.setDofValues(_local_sol);
}

#endif
