[Mesh]
  type = GeneratedMesh
  dim = 2
  nx = 1
  ny = 1
[]

[Problem]
  type = FEProblem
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
[]

[UserObjects]
  [mgxs]
    type = MGXSLibrary
    filename = mgxs.h5
  []
[]

[AuxKernels]
  [rate_Xt]
    type = MGXSReactionRateAux
    variable = rate_Xt
    mgxs_library = mgxs
    reaction = '(n,2n) matrix'
    xsdata_name = mat1
    fluxes = 'flux_g1 flux_g2 flux_g3 flux_g4'
  []
[]

[Executioner]
  type = Steady
[]
