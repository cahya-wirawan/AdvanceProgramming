import math
import csv

def generate_spiral_coordinates(center_x: float, center_y: float, max_radius: float, num_rotations: int, num_points: int, filename: str):
    """
    Generates (x, y) coordinates of points forming an Archimedean spiral and 
    saves them to a CSV file.

    The coordinates are normalized between 0.0 and 1.0. The spiral starts at 
    the center and expands outward.

    Args:
        center_x: The x-coordinate of the spiral's center.
        center_y: The y-coordinate of the spiral's center.
        max_radius: The maximum radius the spiral will reach.
        num_rotations: The number of full 360-degree rotations in the spiral.
        num_points: The total number of points to generate (determines smoothness).
        filename: The path and name of the CSV file to write the coordinates to.
    """
    print(f"--- Generating {num_points} points for a spiral ---")
    print(f"Center: ({center_x:.2f}, {center_y:.2f}), Max Radius: {max_radius:.2f}, Rotations: {num_rotations}")
    print(f"Coordinates will be saved to: {filename}")
    print("-------------------------------------------------")

    # Calculate the total angle the spiral will cover
    total_angle = 2 * math.pi * num_rotations

    # The spiral factor (b) determines how quickly the radius increases with the angle (theta)
    # r = b * theta. Since r_max = b * theta_max, then b = r_max / theta_max
    spiral_factor_b = max_radius / total_angle

    try:
        # Open the file for writing, use newline='' to prevent extra blank rows in CSV
        with open(filename, mode='w', newline='') as file:
            writer = csv.writer(file)

            # Write the header row
            # writer.writerow(['X Coordinate', 'Y Coordinate'])

            for i in range(num_points):
                # Calculate the current angle (theta) based on the point index (i)
                # Angle goes from 0 up to total_angle
                angle = total_angle * i / (num_points - 1)

                # Calculate the radius (r) which increases linearly with the angle
                current_radius = spiral_factor_b * angle

                # Parametric equation for coordinates:
                # x = h + r * cos(theta)
                # y = k + r * sin(theta)
                x = center_x + current_radius * math.cos(angle)
                y = center_y + current_radius * math.sin(angle)

                # Write the coordinate row, formatted to 6 decimal places
                writer.writerow([f"{x:.6f}", f"{y:.6f}"])

        print(f"Generation complete. {num_points} points saved successfully to {filename}.")

    except IOError as e:
        print(f"Error writing to file {filename}: {e}")


# --- Configuration ---
CENTER_X = 0.5
CENTER_Y = 0.5
MAX_RADIUS = 0.45  # Ensures all points are safely between 0.05 and 0.95
NUM_ROTATIONS = 5  # Number of turns the spiral makes
NUM_POINTS = 200   # Total points to draw a smooth curve
OUTPUT_FILENAME = "spiral_coordinates.csv"

# Run the generation function
generate_spiral_coordinates(CENTER_X, CENTER_Y, MAX_RADIUS, NUM_ROTATIONS, NUM_POINTS, OUTPUT_FILENAME)
