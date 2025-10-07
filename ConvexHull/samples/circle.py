import math

def generate_unit_circle_coordinates(center_x: float, center_y: float, radius: float, num_points: int):
    """
    Generates and prints (x, y) coordinates of points forming a circle.

    The coordinates are normalized between 0.0 and 1.0.

    Args:
        center_x: The x-coordinate of the circle's center.
        center_y: The y-coordinate of the circle's center.
        radius: The radius of the circle.
        num_points: The number of points to generate along the circumference.
    """
    # The angle (theta) goes from 0 to 2*pi (a full circle)
    for i in range(num_points):
        # Calculate the current angle in radians
        angle = 2 * math.pi * i / num_points

        # Parametric equation for a circle:
        # x = h + r * cos(theta)
        # y = k + r * sin(theta)

        x = center_x + radius * math.cos(angle)
        y = center_y + radius * math.sin(angle)

        # Print the coordinates formatted to 2 decimal places
        print(f"{x:1.2f},{y:1.2f}")

    print("Generation complete.")

# --- Configuration ---
# To ensure coordinates are between 0.0 and 1.0, we use a center and radius
# that keep the circle within the unit square [0, 1] x [0, 1].
# (0.5 +/- 0.4) results in a range of [0.1, 0.9]
CENTER_X = 0.5
CENTER_Y = 0.5
RADIUS = 0.4
NUMBER_OF_POINTS = 90 # One point for every degree

# Run the generation function
generate_unit_circle_coordinates(CENTER_X, CENTER_Y, RADIUS, NUMBER_OF_POINTS)
