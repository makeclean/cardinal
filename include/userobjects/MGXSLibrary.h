/********************************************************************/
/*                  SOFTWARE COPYRIGHT NOTIFICATION                 */
/*                             Cardinal                             */
/*                                                                  */
/*                  (c) 2021 UChicago Argonne, LLC                  */
/*                        ALL RIGHTS RESERVED                       */
/********************************************************************/

#pragma once

#include "GeneralUserObject.h"

#include <map>
#include <set>

/**
 * Reads an OpenMC multi-group cross section library (the HDF5 file written by
 * openmc.MGXSLibrary.export_to_hdf5, i.e. the "mgxs.h5" file format) into
 * memory and exposes flat, per-group cross sections (and other group-wise
 * quantities) so that other Cardinal objects (e.g. the MGXS reaction-rate and
 * one-group condensation AuxKernels) can use them without having to parse
 * HDF5 themselves.
 *
 * The optional "reactions" subgroup under each temperature group is also read.
 * Only vector reactions (e.g. "(n,Xt)") are supported; matrix reactions (e.g.
 * "(n,2n) matrix") are detected and rejected if requested.
 *
 * Note: only isotropic (angle-independent, i.e. n_ang == 1) datasets are
 * supported by the current readers; angle-dependent MFXS data is ignored.
 */
class MGXSLibrary : public GeneralUserObject
{
public:
  static InputParameters validParams();

  MGXSLibrary(const InputParameters & parameters);

  virtual void initialize() {}
  virtual void finalize() {}
  virtual void execute() {}

  /// Number of energy groups in the library
  unsigned int numGroups() const { return _num_groups; }

  /// Energy group edges (length numGroups() + 1), descending in energy from index 0
  const std::vector<Real> & groupEdges() const { return _edges; }

  /// Names of the xsdata (e.g. material) datasets present in the file
  const std::vector<std::string> & xsdataNames() const { return _xsdata_names; }

  /// All group-wise datasets available for a given xsdata
  std::vector<std::string> availableDatasets(const std::string & xsdata) const;

  /// Whether a group-wise dataset is available for the given xsdata
  bool hasDataset(const std::string & xsdata, const std::string & name) const;

  /**
   * Return a group-wise dataset (e.g. "total", "absorption", "fission",
   * "nu-fission", "kappa-fission", "inverse-velocity", "chi", or a vector
   * reaction such as "(n,Xt)") for the given xsdata. Reaction names may be
   * written with either '-' or '_' as the separator (e.g. "nu_fission" ==
   * "nu-fission").
   * @return a vector of length numGroups()
   */
  const std::vector<Real> & dataset(const std::string & xsdata, const std::string & name) const;

  Real operator()(const std::string & xsdata, const std::string & name, unsigned int group) const
  {
    return dataset(xsdata, name)[group];
  }

protected:
  void readFile(const std::string & filename);

  /// Energy group edges
  std::vector<Real> _edges;

  /// Number of energy groups
  unsigned int _num_groups;

  /// Names of xsdata groups present in the file, in file order
  std::vector<std::string> _xsdata_names;

  /// xsdata name -> dataset name -> group-wise values
  std::map<std::string, std::map<std::string, std::vector<Real>>> _data;

  /// xsdata name -> names of matrix reactions that were skipped
  std::map<std::string, std::set<std::string>> _matrix_reactions;

  /// Which temperature dataset to read (Kelvin); must match a "<T>K" dataset in the file
  const Real _temperature;

  /// Whether to prefer/require a fissionable xsdata when one is present
  const bool _verbose;
};
