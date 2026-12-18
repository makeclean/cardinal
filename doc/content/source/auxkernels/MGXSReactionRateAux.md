# MGXSReactionRateAux

!syntax description /AuxKernels/MGXSReactionRateAux

## Description

`MGXSReactionRateAux` computes an element-wise reaction rate
`R = sum_g Sigma_g phi_g` for a named reaction using per-group cross
sections from a [MGXSLibrary](MGXSLibrary.md) UserObject and per-group
scalar flux AuxVariables (e.g. the `mgxs_flux_gN_neutron` variables
created by the MGXS action).

The `reaction` parameter accepts any vector reaction available in the
library, including additional reactions such as `(n,Xt)` stored in the
optional `reactions` subgroup of an OpenMC `mgxs.h5` file.

An integral over a region is obtained by applying an
`ElementIntegralVariablePostprocessor` to the reaction-rate variable:

```ini
[AuxKernels]
  [Xt_rate]
    type = MGXSReactionRateAux
    variable = Xt_rate
    mgxs_library = mgxs
    xsdata_name = 'clad'
    reaction = '(n,Xt)'
    fluxes = 'mgxs_flux_g1_neutron mgxs_flux_g2_neutron'
  []
[]

[Postprocessors]
  [Xt_rate_int]
    type = ElementIntegralVariablePostprocessor
    variable = Xt_rate
    block = 'clad'
  []
[]
```

For a flux-weighted region average cross section, divide the
reaction-rate integral by the corresponding flux integral:

```ini
[Postprocessors]
  [Xt_sigma_1g]
    type = ParsedPostprocessor
    expression = 'Xt_rate_int / (flux_g1_int + flux_g2_int)'
    pp_names = 'Xt_rate_int flux_g1_int flux_g2_int'
  []
[]
```

Note that the element-wise [MGXSOneGroupSigmaAux](MGXSOneGroupSigmaAux.md)
value should not be volume-integrated to obtain a region-averaged
cross section; use the ratio of integrals above instead.

## Example Input Syntax

!listing test/tests/auxkernels/mgxs_library/test.i
  block=AuxKernels

!syntax parameters /AuxKernels/MGXSReactionRateAux

!syntax inputs /AuxKernels/MGXSReactionRateAux
