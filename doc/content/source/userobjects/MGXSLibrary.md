# MGXSLibrary

!syntax description /UserObjects/MGXSLibrary

## Description

`MGXSLibrary` reads a multi-group cross section library written by
`openmc.MGXSLibrary.export_to_hdf5` (the `mgxs.h5` file format) into
memory and exposes flat, per-group datasets (e.g. `total`, `absorption`,
`fission`, `nu-fission`, `kappa-fission`, `inverse-velocity`, `chi`) so
that other Cardinal objects can use them without parsing HDF5 themselves.

The optional `reactions` subgroup under each `<T>K` temperature group is
also read. This subgroup is written by OpenMC when additional reactions
are requested, for example through `extra_mgxs_types` in
`openmc.Model.convert_to_multigroup()`. Vector reactions such as `(n,Xt)`
are exposed through the same `dataset()` interface as the standard
datasets and can be used directly with the MGXS reaction-rate and
one-group cross-section AuxKernels.

Only angle-independent (isotropic) datasets are supported at present.
Matrix reactions such as `(n,2n) matrix` are detected but not supported;
requesting one produces an explicit error. Files without a `reactions`
subgroup continue to work unchanged.

## Example Input Syntax

!listing test/tests/auxkernels/mgxs_library/test.i
  block=UserObjects

!syntax parameters /UserObjects/MGXSLibrary

!syntax inputs /UserObjects/MGXSLibrary
