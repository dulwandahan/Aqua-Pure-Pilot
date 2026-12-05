import unittest
from vision import choose
class TargetTests(unittest.TestCase):
    def test_empty(self): self.assertEqual(choose([],320),(False,0))
    def test_center(self): self.assertEqual(choose([(140,0,180,40,.9)],320),(True,0))
    def test_left(self): self.assertEqual(choose([(0,0,80,40,.9)],320),(True,-75))
    def test_right(self): self.assertEqual(choose([(240,0,320,40,.9)],320),(True,75))
    def test_confidence(self): self.assertEqual(choose([(0,0,80,40,.4),(240,0,320,40,.9)],320),(True,75))
if __name__=='__main__': unittest.main()
