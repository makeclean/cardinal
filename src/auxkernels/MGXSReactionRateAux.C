/********************************************************************/
/*                  SOFTWARE COPYRIGHT NOTIFICATION                 */
/*                             Cardinal                             */
/*                                                                  */
/*                  (c) 2021 UChicago Argonne, LLC                  */
/*                        ALL RIGHTS RESERVED                       */
/********************************************************************/

#ifdef ENABLE_OPENMC_COUPLING

#include "MGXSReactionRateAux.h"

#include "MGXSLibrary.h"

registerMooseObject("CardinalApp", MGXSReactionRateAux);

InputParameters
MGXSReactionRateAux::validParams()
{
  InputParameters params = AuxKernel::validParams();
  params.addClassDescription("Computes an element-wise reaction rate "
                             "R = sum_g Sigma_g * phi_g for a named reaction "
                             "using per-group cross sections from an "
                             "MGXSLibrary UserObject and per-group scalar "
                             "flux AuxVariables.");
  params.addRequiredParam<UserObjectName>(
      "mgxs_library", "The MGXSLibrary UserObject containing the cross sections.");
  params.addRequiredParam<std::string>(
      "reaction",
      "The reaction / dataset name to use for the cross section (e.g. \"total\", "
      "\"absorption\", \"fission\", \"nu_fission\", \"kappa_fission\", or a vector "
      "reaction such as \"(n,Xt)\").");
  params.addRequiredCoupledVar("fluxes",
                               "The per-group scalar flux variables (one per energy group).");
  params.addParam<std::string>(
      "xsdata_name", "", "Name of the xsdata dataset within the library. Required when the "
                          "library contains more than one xsdata dataset.");
  return params;
}

MGXSReactionRateAux::MGXSReactionRateAux(const InputParameters & parameters)
  : AuxKernel(parameters), _num_groups(0)
{
  const MGXSLibrary & mgxs = getUserObject<MGXSLibrary>("mgxs_library");
  _num_groups = mgxs.numGroups();

  const auto coupled_count = coupledComponents("fluxes");
  if (coupled_count != _num_groups)
    paramError("fluxes",
               "The number of coupled flux variables (",
               coupled_count,
               ") must equal the number of energy groups in the MGXSLibrary (",
               _num_groups,
               ")");

  std::string xsdata = getParam<std::string>("xsdata_name");
  if (xsdata.empty())
  {
    if (mgxs.xsdataNames().size() != 1)
      paramError("xsdata_name",
                 "The MGXSLibrary contains multiple xsdata datasets; please specify which one "
                 "to use via 'xsdata_name'.");
    xsdata = mgxs.xsdataNames()[0];
  }

  const std::string reaction = getParam<std::string>("reaction");
  _sigma = mgxs.dataset(xsdata, reaction);

  for (unsigned int i = 0; i < coupled_count; ++i)
    _fluxes.emplace_back(&coupledValue("fluxes", i));
}

Real
MGXSReactionRateAux::computeValue()
{
  Real rate = 0.0;
  for (unsigned int i = 0; i < _fluxes.size(); ++i)
    rate += _sigma[i] * (*_fluxes[i])[_qp];
  return rate;
}

#endif
