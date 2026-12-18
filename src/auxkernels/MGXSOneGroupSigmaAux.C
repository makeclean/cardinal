/********************************************************************/
/*                  SOFTWARE COPYRIGHT NOTIFICATION                 */
/*                             Cardinal                             */
/*                                                                  */
/*                  (c) 2021 UChicago Argonne, LLC                  */
/*                        ALL RIGHTS RESERVED                       */
/********************************************************************/

#ifdef ENABLE_OPENMC_COUPLING

#include "MGXSOneGroupSigmaAux.h"

#include "MGXSLibrary.h"

registerMooseObject("CardinalApp", MGXSOneGroupSigmaAux);

InputParameters
MGXSOneGroupSigmaAux::validParams()
{
  InputParameters params = AuxKernel::validParams();
  params.addClassDescription("Computes an element-wise one-group "
                             "(flux-weighted) cross section "
                             "Sigma_1g = sum_g Sigma_g phi_g / sum_g phi_g "
                             "for a named reaction.");
  params.addRequiredParam<UserObjectName>(
      "mgxs_library", "The MGXSLibrary UserObject containing the cross sections.");
  params.addRequiredParam<std::string>("reaction",
                                       "The reaction / dataset name to use for the cross section.");
  params.addRequiredCoupledVar(
      "fluxes", "The per-group scalar flux variables (one per energy group).");
  params.addParam<std::string>("xsdata_name", "", "Name of the xsdata dataset within the library.");
  return params;
}

MGXSOneGroupSigmaAux::MGXSOneGroupSigmaAux(const InputParameters & parameters)
  : AuxKernel(parameters)
{
  const MGXSLibrary & mgxs = getUserObject<MGXSLibrary>("mgxs_library");
  const unsigned int num_groups = mgxs.numGroups();

  const auto coupled_count = coupledComponents("fluxes");
  if (coupled_count != num_groups)
    paramError("fluxes",
               "The number of coupled flux variables (",
               coupled_count,
               ") must equal the number of energy groups in the MGXSLibrary (",
               num_groups,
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

  _sigma = mgxs.dataset(xsdata, getParam<std::string>("reaction"));

  for (unsigned int i = 0; i < coupled_count; ++i)
    _fluxes.emplace_back(&coupledValue("fluxes", i));
}

Real
MGXSOneGroupSigmaAux::computeValue()
{
  Real num = 0.0;
  Real den = 0.0;
  for (unsigned int i = 0; i < _fluxes.size(); ++i)
  {
    const Real flux = (*_fluxes[i])[_qp];
    num += _sigma[i] * flux;
    den += flux;
  }
  return den > 0.0 ? num / den : 0.0;
}

#endif
