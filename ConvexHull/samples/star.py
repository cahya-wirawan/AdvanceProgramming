import math

def generate_star_coordinates(center_x: float, center_y: float, outer_radius: float, inner_radius: float, num_points: int):
    """
    Generates and prints (x, y) coordinates of points forming a regular N-pointed star.

    The coordinates are normalized between 0.0 and 1.0.

    Args:
        center_x: The x-coordinate of the star's center.
        center_y: The y-coordinate of the star's center.
        outer_radius: The radius to the tips of the star.
        inner_radius: The radius to the inner corners of the star.
        num_points: The number of vertices (tips + inner points) to generate.
                    (Must be an even number, typically 10 for a 5-pointed star).
    """
    # Start the star point upwards (offset by -pi/2 radians, or 270 degrees)
    # This aligns the first point (i=0, an outer tip) vertically.
    start_angle_offset = -math.pi / 2

    for i in range(num_points):
        # Determine the radius to use (alternating between outer and inner)
        current_radius = outer_radius if i % 2 == 0 else inner_radius

        # Calculate the current angle in radians.
        # We divide by num_points to distribute the points evenly around 2*pi.
        angle = start_angle_offset + 2 * math.pi * i / num_points

        # Parametric equation for coordinates:
        # x = h + r * cos(theta)
        # y = k + r * sin(theta)

        x = center_x + current_radius * math.cos(angle)
        y = center_y + current_radius * math.sin(angle)

        # Print the coordinates formatted to 6 decimal places
        print(f"{x:1.2f},{y:1.2f}")


# --- Configuration ---
# To ensure coordinates are between 0.0 and 1.0, we use a center and radii
# that keep the star within the unit square [0, 1] x [0, 1].
CENTER_X = 0.5
CENTER_Y = 0.5
OUTER_RADIUS = 0.4 # Ensures tips are between 0.1 and 0.9
INNER_RADIUS = 0.15 # Determines the "spikiness" of the star
NUMBER_OF_POINTS = 10 # 5 outer tips + 5 inner points = 10 vertices

# Run the generation function
generate_star_coordinates(CENTER_X, CENTER_Y, OUTER_RADIUS, INNER_RADIUS, NUMBER_OF_POINTS)
