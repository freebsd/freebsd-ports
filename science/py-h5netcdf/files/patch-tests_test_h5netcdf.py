-- Allow ValueError as well as IndexError for out-of-bounds negative-slice
-- assignment with netCDF4 1.7.5 and NumPy 2.x. The test only cares that the
-- assignment is rejected without resizing the dimension.
--- h5netcdf/tests/test_h5netcdf.py.orig
+++ h5netcdf/tests/test_h5netcdf.py
@@ -2143,7 +2143,7 @@
     with netcdf_write_module.Dataset(tmp_local_netcdf, "w") as ds:
         ds.createDimension("time", None)
         variable = ds.createVariable("sensor", "i4", ("time",), fill_value=-1)
         variable[:] = [0, 1]
-        with pytest.raises(IndexError):
+        with pytest.raises((IndexError, ValueError)):
             variable[-3:] = [9, 8, 7]
         assert variable.shape == (2,)
         np.testing.assert_array_equal(variable[:], [0, 1])
