from geometry.circle import area as circle_area
from geometry.circle import circumference
from geometry.square import area as square_area
from geometry.square import perimeter as square_perimeter
from geometry.rectangle import area as rectangle_area
from geometry.rectangle import perimeter as rectangle_perimeter

print("Circle area (radius 5):", circle_area(5))
print("Circle circumference (radius 5):", circumference(5))
print("Square area (side 4):", square_area(4))
print("Square perimeter (side 4):", square_perimeter(4))
print("Rectangle area (4 x 6):", rectangle_area(4, 6))
print("Rectangle perimeter (4 x 6):", rectangle_perimeter(4, 6))
