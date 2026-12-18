# MGXSOneGroupSigmaAux

!syntax description /AuxKernels/MGXSOneGroupSigmaAux

## Description

`MGXSOneGroupSigmaAux` computes an element-wise one-group, flux-weighted
cross section `Sigma_1g = sum_g Sigma_g phi_g / sum_g phi_g` for a named
reaction. This is the quantity that can be used as a one-group cross
section for sensitivity calculations.

## Example Input Syntax

!listing test/tests/auxkernels/mgxs_library/test.i
  block=AuxKernels

!syntax parameters /AuxKernels/MGXSOneGroupSigmaAux

!syntax inputs /AuxKernels/MGXSOneGroupSigmaAux
