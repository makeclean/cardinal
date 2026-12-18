# MGXSGroupReactionRateArrayAux

!syntax description /AuxKernels/MGXSGroupReactionRateArrayAux

## Description

Array-variable analogue of [MGXSReactionRateAux](MGXSReactionRateAux.md):
computes per-group reaction rates `R_g = Sigma_g phi_g` into an array
AuxVariable with one component per energy group.

## Example Input Syntax

!listing test/tests/auxkernels/mgxs_library/test.i
  block=AuxKernels

!syntax parameters /AuxKernels/MGXSGroupReactionRateArrayAux

!syntax inputs /AuxKernels/MGXSGroupReactionRateArrayAux
