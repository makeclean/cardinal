# MGXSGroupSigmaArrayAux

!syntax description /AuxKernels/MGXSGroupSigmaArrayAux

## Description

`MGXSGroupSigmaArrayAux` copies a group-wise cross section (or other
per-group dataset) from a [MGXSLibrary](MGXSLibrary.md) UserObject into an
array AuxVariable with one component per energy group, so that the values
can be combined with e.g. `ArrayParsedAux` or multiplied by a flux array
variable.

To pack existing scalar per-group variables into an array variable, use the
framework's `BuildArrayVariableAux` (see the test input below).

## Example Input Syntax

!listing test/tests/auxkernels/mgxs_library/test.i
  block=AuxKernels

!syntax parameters /AuxKernels/MGXSGroupSigmaArrayAux

!syntax inputs /AuxKernels/MGXSGroupSigmaArrayAux
