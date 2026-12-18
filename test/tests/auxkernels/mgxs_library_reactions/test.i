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
  [rate_Xt]
    order = CONSTANT
    family = MONOMIAL
  []
  [sigma1_Xt]
    order = CONSTANT
    family = MONOMIAL
  []
  [rate_Xt_arr]
    components = 4
    order = CONSTANT
    family = MONOMIAL
  []
  [sigma_Xt_arr]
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
  [rate_Xt]
    type = MGXSReactionRateAux
    variable = rate_Xt
    mgxs_library = mgxs
    reaction = '(n,Xt)'
    xsdata_name = mat1
    fluxes = 'flux_g1 flux_g2 flux_g3 flux_g4'
  []
  [sigma1_Xt]
    type = MGXSOneGroupSigmaAux
    variable = sigma1_Xt
    mgxs_library = mgxs
    reaction = '(n,Xt)'
    xsdata_name = mat1
    fluxes = 'flux_g1 flux_g2 flux_g3 flux_g4'
  []
  [rate_Xt_arr]
    type = MGXSGroupReactionRateArrayAux
    variable = rate_Xt_arr
    mgxs_library = mgxs
    reaction = '(n,Xt)'
    xsdata_name = mat1
    fluxes = 'flux_g1 flux_g2 flux_g3 flux_g4'
  []
  [sigma_Xt_arr]
    type = MGXSGroupSigmaArrayAux
    variable = sigma_Xt_arr
    mgxs_library = mgxs
    reaction = '(n,Xt)'
    xsdata_name = mat1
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
  [flux_g1_int]
    type = ElementIntegralVariablePostprocessor
    variable = flux_g1
  []
  [flux_g2_int]
    type = ElementIntegralVariablePostprocessor
    variable = flux_g2
  []
  [flux_g3_int]
    type = ElementIntegralVariablePostprocessor
    variable = flux_g3
  []
  [flux_g4_int]
    type = ElementIntegralVariablePostprocessor
    variable = flux_g4
  []
  [rate_Xt_int]
    type = ElementIntegralVariablePostprocessor
    variable = rate_Xt
  []
  [sigma1_Xt_int]
    type = ElementIntegralVariablePostprocessor
    variable = sigma1_Xt
  []
  [rate_Xt_arr_g1]
    type = ElementIntegralArrayVariablePostprocessor
    variable = rate_Xt_arr
    component = 0
  []
  [rate_Xt_arr_g4]
    type = ElementIntegralArrayVariablePostprocessor
    variable = rate_Xt_arr
    component = 3
  []
  [sigma_Xt_arr_g1]
    type = ElementIntegralArrayVariablePostprocessor
    variable = sigma_Xt_arr
    component = 0
  []
  [sigma_Xt_arr_g4]
    type = ElementIntegralArrayVariablePostprocessor
    variable = sigma_Xt_arr
    component = 3
  []
  [sigma_Xt_1g]
    type = ParsedPostprocessor
    expression = 'rate_Xt_int / (flux_g1_int + flux_g2_int + flux_g3_int + flux_g4_int)'
    pp_names = 'rate_Xt_int flux_g1_int flux_g2_int flux_g3_int flux_g4_int'
  []
[]

[Executioner]
  type = Steady
[]

[Outputs]
  csv = true
[]
