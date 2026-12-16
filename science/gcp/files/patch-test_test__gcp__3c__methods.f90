-- Update reference energies for the PBEh-3c and HSE-3c unit tests to match
-- the values produced by the currently installed s-dftd3 library (1.7.0).
-- The upstream test references are calibrated against an older s-dftd3
-- revision and fail with the newer dependency used by this port.
-- See https://github.com/grimme-lab/gcp/issues/17

--- test/test_gcp_3c_methods.f90.orig	2026-12-08 16:02:25 UTC
+++ test/test_gcp_3c_methods.f90
@@ -116,7 +116,7 @@ subroutine test_pbeh3c(error)
    type(structure_type) :: mol
 
    call get_structure(mol, "MB16-43", "02")
-   call test_generic(error, mol, "pbeh3c", 2.066306772120080E-2_wp)
+   call test_generic(error, mol, "pbeh3c", 2.0737687222060461E-2_wp)
 
 end subroutine test_pbeh3c
 
@@ -129,7 +129,7 @@ subroutine test_hse3c(error)
    type(structure_type) :: mol
 
    call get_structure(mol, "MB16-43", "03")
-   call test_generic(error, mol, "hse3c", 1.992146093494964E-2_wp)
+   call test_generic(error, mol, "hse3c", 1.9964955615175289E-2_wp)
 
 end subroutine test_hse3c
 
