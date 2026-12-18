/********************************************************************/
/*                  SOFTWARE COPYRIGHT NOTIFICATION                 */
/*                             Cardinal                             */
/*                                                                  */
/*                  (c) 2021 UChicago Argonne, LLC                  */
/*                        ALL RIGHTS RESERVED                       */
/********************************************************************/

#ifdef ENABLE_OPENMC_COUPLING

#include "MGXSLibrary.h"

#include "openmc/hdf5_interface.h"

#include <algorithm>
#include <fstream>

registerMooseObject("CardinalApp", MGXSLibrary);

InputParameters
MGXSLibrary::validParams()
{
  InputParameters params = GeneralUserObject::validParams();
  params.addRequiredParam<FileName>("filename", "Path to an mgxs.h5 file produced by "
                                                 "openmc.MGXSLibrary.export_to_hdf5");
  params.addParam<Real>("temperature",
                        294.0,
                        "Temperature (Kelvin) of the dataset to read. The file must contain a "
                        "\"<T>K\" dataset closest to this value.");
  params.addParam<bool>(
      "verbose", false, "Print a summary of the datasets read from the library.");
  params.addClassDescription(
      "Reads a multi-group cross section library (mgxs.h5, written by "
      "openmc.MGXSLibrary.export_to_hdf5) into memory so that other objects can "
      "query per-group cross sections.");
  return params;
}

MGXSLibrary::MGXSLibrary(const InputParameters & parameters)
  : GeneralUserObject(parameters),
    _temperature(getParam<Real>("temperature")),
    _verbose(getParam<bool>("verbose"))
{
  const auto filename = getParam<FileName>("filename");
  {
    std::ifstream in(filename.c_str(), std::ios::binary);
    if (!in.good())
      paramError("filename", "Could not open MGXS library file: ", filename);
  }

  readFile(filename);
}

namespace
{
/// Normalize a dataset name so that '-' and '_' are interchangeable.
std::string
normalize(const std::string & s)
{
  std::string out = s;
  std::replace(out.begin(), out.end(), '-', '_');
  std::transform(out.begin(), out.end(), out.begin(), ::tolower);
  return out;
}

/// Whether the dataset shape describes an isotropic vector reaction.
bool
is_vector_reaction_shape(const std::vector<hsize_t> & shape, unsigned int num_groups)
{
  if (shape.size() == 1)
    return shape[0] == num_groups;

  // Angle-dependent data with a single polar/azimuthal bin is equivalent to
  // the isotropic representation.
  if (shape.size() == 3)
    return shape[0] * shape[1] == 1 && shape[2] == num_groups;

  return false;
}

/// Whether the dataset shape describes a group-to-group matrix reaction.
bool
is_matrix_reaction_shape(const std::vector<hsize_t> & shape)
{
  return shape.size() == 2;
}
} // namespace

void
MGXSLibrary::readFile(const std::string & filename)
{
  hid_t file = openmc::file_open(filename, 'r');

  int ng = 0;
  openmc::read_attr_int(file, "energy_groups", &ng);
  _num_groups = ng;

  auto edge_shape = openmc::attribute_shape(file, "group structure");
  std::vector<double> edges(edge_shape[0]);
  openmc::read_attr_double(file, "group structure", edges.data());
  _edges.assign(edges.begin(), edges.end());

  const std::string temp_label = std::to_string(static_cast<int>(std::lround(_temperature))) + "K";

  auto groups = openmc::group_names(file);
  for (const auto & xs_name : groups)
  {
    hid_t xs_grp = openmc::open_group(file, xs_name);

    hid_t temp_grp;
    try
    {
      temp_grp = openmc::open_group(xs_grp, temp_label);
    }
    catch (...)
    {
      openmc::close_group(xs_grp);
      continue;
    }

    auto datasets = openmc::dataset_names(temp_grp);
    std::map<std::string, std::vector<Real>> dmap;
    for (const auto & dname : datasets)
    {
      std::vector<double> values;
      try
      {
        openmc::read_dataset(temp_grp, dname.c_str(), values, true);
      }
      catch (...)
      {
        continue;
      }

      // Isotropic data is stored with a leading n_ang = 1 dimension in older
      // files (flattened value count == num_groups). Angle-dependent data
      // (n_ang > 1) is not supported.
      if (values.size() == _num_groups)
      {
        dmap[normalize(dname)] = values;
        if (_verbose)
          _console << "  read dataset '" << xs_name << "/" << dname << "' (" << values.size()
                   << " groups)" << std::endl;
      }
      else if (!values.empty() && values.size() % _num_groups == 0)
      {
        const unsigned int n_ang = values.size() / _num_groups;
        if (n_ang == 1)
          dmap[normalize(dname)] = values;
      }
    }

    // Additional reactions are stored in an optional subgroup. Only vector
    // reactions are supported by the flat, per-group accessors.
    if (openmc::object_exists(temp_grp, "reactions"))
    {
      hid_t rxn_grp = openmc::open_group(temp_grp, "reactions");
      for (const auto & rname : openmc::dataset_names(rxn_grp))
      {
        hid_t dset = openmc::open_dataset(rxn_grp, rname.c_str());
        const auto shape = openmc::object_shape(dset);
        openmc::close_dataset(dset);

        const auto key = normalize(rname);
        if (is_matrix_reaction_shape(shape))
        {
          _matrix_reactions[xs_name].insert(key);
          if (_verbose)
            _console << "  skipped matrix reaction '" << xs_name << "/reactions/" << rname
                     << "' (only vector reactions are supported)" << std::endl;
          continue;
        }

        if (!is_vector_reaction_shape(shape, _num_groups))
        {
          mooseWarning("MGXSLibrary: skipping reaction dataset '",
                       xs_name,
                       "/reactions/",
                       rname,
                       "' because only isotropic vector reactions are supported");
          continue;
        }

        std::vector<double> values;
        try
        {
          openmc::read_dataset(rxn_grp, rname.c_str(), values, true);
        }
        catch (...)
        {
          mooseError("MGXSLibrary: failed to read reaction dataset '",
                     xs_name,
                     "/reactions/",
                     rname,
                     "'");
        }

        if (values.size() != _num_groups)
          mooseError("MGXSLibrary: reaction dataset '",
                     xs_name,
                     "/reactions/",
                     rname,
                     "' has ",
                     values.size(),
                     " values; expected ",
                     _num_groups);

        if (dmap.count(key))
          mooseError("MGXSLibrary: reaction '",
                     rname,
                     "' for xsdata '",
                     xs_name,
                     "' collides with an existing dataset of the same normalized name");

        dmap[key] = values;
        if (_verbose)
          _console << "  read reaction '" << xs_name << "/reactions/" << rname << "' ("
                   << values.size() << " groups)" << std::endl;
      }
      openmc::close_group(rxn_grp);
    }

    openmc::close_group(temp_grp);
    openmc::close_group(xs_grp);

    if (!dmap.empty())
    {
      _data[xs_name] = dmap;
      _xsdata_names.push_back(xs_name);
    }
  }
  openmc::file_close(file);

  if (_data.empty())
    mooseError("MGXSLibrary: no isotropic datasets found in '", filename, "' for temperature '",
               temp_label, "'");

  if (_verbose)
    _console << "MGXSLibrary: read " << _xsdata_names.size() << " xsdata group(s), " << _num_groups
             << " energy groups from '" << filename << "'" << std::endl;
}

std::vector<std::string>
MGXSLibrary::availableDatasets(const std::string & xsdata) const
{
  auto it = _data.find(xsdata);
  if (it == _data.end())
    mooseError("MGXSLibrary: xsdata '", xsdata, "' not found in the library file");
  std::vector<std::string> out;
  for (const auto & kv : it->second)
    out.push_back(kv.first);
  return out;
}

bool
MGXSLibrary::hasDataset(const std::string & xsdata, const std::string & name) const
{
  auto it = _data.find(xsdata);
  return it != _data.end() && it->second.count(normalize(name)) > 0;
}

const std::vector<Real> &
MGXSLibrary::dataset(const std::string & xsdata, const std::string & name) const
{
  const auto key = normalize(name);
  const auto matrix_it = _matrix_reactions.find(xsdata);
  if (matrix_it != _matrix_reactions.end() && matrix_it->second.count(key) > 0)
    mooseError("MGXSLibrary: reaction '",
               name,
               "' for xsdata '",
               xsdata,
               "' is a matrix reaction; only vector reactions are supported");

  auto it = _data.find(xsdata);
  if (it == _data.end())
    mooseError("MGXSLibrary: xsdata '", xsdata, "' not found in the library file");
  auto dit = it->second.find(key);
  if (dit == it->second.end())
    mooseError("MGXSLibrary: dataset '", name, "' not present for xsdata '", xsdata, "'");
  return dit->second;
}

#endif
