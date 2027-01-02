import math
import sys
import unittest

sys.path.insert(0, sys.argv.pop(1))
import metaunits as mu
from metaunits import QuantityType as Q, UnitType as U


class BindingsTest(unittest.TestCase):
    def test_conversion(self):
        self.assertEqual(mu.convert(U.kPa, U.Pa, 1), 1000)
        self.assertAlmostEqual(mu.convert(U.kPa, U.mmH2O, 1), 1000 / 9.80665)
        self.assertAlmostEqual(mu.convert(U.C, U.K, 0), 273.15)
        self.assertTrue(mu.is_compatible(U.kPa, U.Pa))
        self.assertFalse(mu.is_compatible(U.C, U.delta_C))
        self.assertTrue(math.isnan(mu.convert(U.C, U.delta_C, 1)))
        with self.assertRaises(TypeError):
            mu.convert(Q.Pressure, U.Pa, 1)
        with self.assertRaises(TypeError):
            mu.get_unit(2**32)

    def test_metadata(self):
        self.assertEqual(mu.get_unit(U.C).transform, mu.Transform.Affine)
        self.assertEqual(mu.get_unit(U.mmH2O).symbol, "mmH₂O")
        self.assertEqual(mu.get_quantity(Q.Pressure).dimension, (-1, 1, -2, 0, 0, 0, 0))
        self.assertEqual([u.type for u in mu.get_compatible_units(Q.Pressure)],
                         [U.Pa, U.kPa, U.mmH2O])
        self.assertEqual([u.type for u in mu.get_units()], list(U))
        self.assertEqual([q.type for q in mu.get_quantities()], list(Q))
        for unit in mu.get_units():
            self.assertEqual(mu.find_unit(unit.type.name), unit)
        for quantity in mu.get_quantities():
            self.assertEqual(mu.find_quantity(quantity.type.name), quantity)
        self.assertIsNone(mu.find_unit("KPA"))
        self.assertIsNone(mu.find_unit("Pa\0extra"))
        self.assertIsNone(mu.find_quantity("Pressure\0extra"))


if __name__ == "__main__":
    unittest.main()
