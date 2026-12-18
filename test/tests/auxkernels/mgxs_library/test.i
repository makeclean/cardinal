[Mesh]
  type = GeneratedMesh
  dim = 2
  nx = 2
  ny = 2
[]

[Problem]
  type = FEProblem
  []

[Variables]
  [u]
    order = FIRST
    family = LAGRANGE
  []
[]

[AuxVariables]
  [flux_g1]
    order = CONSTANT
    family = MONOMIAL
  []
  [flux_g2]
    order = CONSTANT
    family = MONOMIAL
  []
  [flux_g3]
    order = CONSTANT
    family = MONOMIAL
  []
  [flux_g4]
    order = CONSTANT
    family = MONOMIAL
  []
  [rate_total]
    order = CONSTANT
    family = MONOMIAL
  []
  [sigma1_abs]
    order = CONSTANT
    family = MONOMIAL
  []
  [rate_arr]
    components = 4
    order = CONSTANT
    family = MONOMIAL
  []
  [sigma_arr]
    components = 4
    order = CONSTANT
    family = MONOMIAL
  []
  [flux_from_vars]
    components = 4
    order = CONSTANT
    family = MONOMIAL
  []
[]

[UserObjects]
  [mgxs]
    type = MGXSLibrary
    filename = mgxs.h5
    verbose = true
  []
[]

[AuxKernels]
  [flux1]
    type = ConstantAux
    variable = flux_g1
    value = 1.0
  []
  [flux2]
    type = ConstantAux
    variable = flux_g2
    value = 2.0
  []
  [flux3]
    type = ConstantAux
    variable = flux_g3
    value = 3.0
  []
  [flux4]
    type = ConstantAux
    variable = flux_g4
    value = 4.0
  []
  [rate_total]
    type = MGXSReactionRateAux
    variable = rate_total
    mgxs_library = mgxs
    reaction = total
    xsdata_name = mat1
    fluxes = 'flux_g1 flux_g2 flux_g3 flux_g4'
  []
  [sigma1_abs]
    type = MGXSOneGroupSigmaAux
    variable = sigma1_abs
    mgxs_library = mgxs
    reaction = absorption
    xsdata_name = mat1
    fluxes = 'flux_g1 flux_g2 flux_g3 flux_g4'
  []
  [rate_arr]
    type = MGXSGroupReactionRateArrayAux
    variable = rate_arr
    mgxs_library = mgxs
    reaction = total
    xsdata_name = mat1
    fluxes = 'flux_g1 flux_g2 flux_g3 flux_g4'
  []
  [sigma_arr]
    type = MGXSGroupSigmaArrayAux
    variable = sigma_arr
    mgxs_library = mgxs
    reaction = total
    xsdata_name = mat1
  []
  [flux_from_vars]
    type = BuildArrayVariableAux
    variable = flux_from_vars
    component_variables = 'flux_g1 flux_g2 flux_g3 flux_g4'
  []
[]

[Kernels]
  [diff]
    type = Diffusion
    variable = u
  []
[]

[BCs]
  [left]
    type = DirichletBC
    variable = u
    boundary = left
    value = 0
  []
  [right]
    type = DirichletBC
    variable = u
    boundary = right
    value = 1
  []
[]

[Postprocessors]
  [flux1_int]
    type = ElementIntegralVariablePostprocessor
    variable = flux_g1
  []
  [flux4_int]
    type = ElementIntegralVariablePostprocessor
    variable = flux_g4
  []
  [rate_total_int]
    type = ElementIntegralVariablePostprocessor
    variable = rate_total
  []
  [sigma1_abs_int]
    type = ElementIntegralVariablePostprocessor
    variable = sigma1_abs
  []
  [rate_arr_g1]
    type = ElementIntegralArrayVariablePostprocessor
    variable = rate_arr
    component = 0
  []
  [rate_arr_g4]
    type = ElementIntegralArrayVariablePostprocessor
    variable = rate_arr
    component = 3
  []
  [sigma_arr_g1]
    type = ElementIntegralArrayVariablePostprocessor
    variable = sigma_arr
    component = 0
  []
  [flux_from_vars_g1]
    type = ElementIntegralArrayVariablePostprocessor
    variable = flux_from_vars
    component = 0
  []
  [flux_from_vars_g4]
    type = ElementIntegralArrayVariablePostprocessor
    variable = flux_from_vars
    component = 3
  []
[]

[Executioner]
  type = Steady
[]

[Outputs]
  csv = true
[]
