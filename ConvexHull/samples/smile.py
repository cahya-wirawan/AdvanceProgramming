import math
import csv

def _get_circle_points(cx: float, cy: float, radius: float, start_angle: float, end_angle: float, num_points: int, shape_label: str) -> list:
    """Helper function to generate points for a circle or an arc."""
    points = []
    # Ensure a minimum of 2 points for proper angle calculation
    num_points = max(2, num_points)
    
    angle_range = end_angle - start_angle

    for i in range(num_points):
        # Calculate the angle for the current point. 
        # For a full circle (2*pi), we use num_points in the denominator to avoid duplicating the start point.
        # For an arc, we use num_points - 1 to include both start and end points.
        if angle_range == 2 * math.pi:
            # We don't want to repeat the start point for a closed shape
            angle = start_angle + angle_range * i / num_points
        else:
            # For arcs, include start and end point
            angle = start_angle + angle_range * i / (num_points - 1)

        # Parametric equation for coordinates: x = h + r * cos(theta), y = k + r * sin(theta)
        x = cx + radius * math.cos(angle)
        y = cy + radius * math.sin(angle)
        
        # Store as (x, y, label)
        points.append((x, y, shape_label))
        
    return points

def generate_smiling_face_coordinates(center_x: float, center_y: float, head_radius: float, eye_radius: float, eye_offset_h: float, eye_offset_v: float, mouth_radius: float, num_points_per_shape: int, filename: str):
    """
    Generates (x, y) coordinates of points forming a smiling face shape 
    (head, two eyes, and a mouth arc) and saves them to a CSV file.

    All coordinates are normalized between 0.0 and 1.0. A 'Shape' column
    is included to identify each feature for plotting.
    """
    print(f"--- Generating Smiling Face Coordinates ---")
    print(f"Center: ({center_x:.2f}, {center_y:.2f}), Head Radius: {head_radius:.2f}")
    print(f"Total points: ~{int(2.5 * num_points_per_shape)}")
    print(f"Coordinates will be saved to: {filename}")
    print("-------------------------------------------------")

    all_points = []
    
    # 1. Generate Head (Full Circle)
    head_points = _get_circle_points(
        cx=center_x, cy=center_y, 
        radius=head_radius, 
        start_angle=0, end_angle=2 * math.pi, 
        num_points=num_points_per_shape, 
        shape_label="Head"
    )
    all_points.extend(head_points)

    # 2. Generate Eyes (Two smaller circles)
    # Left Eye Center: offset horizontally left and vertically up
    left_eye_points = _get_circle_points(
        cx=center_x - eye_offset_h, cy=center_y + eye_offset_v, 
        radius=eye_radius, 
        start_angle=0, end_angle=2 * math.pi, 
        num_points=num_points_per_shape // 4, # Fewer points needed for smaller eyes
        shape_label="Left Eye"
    )
    all_points.extend(left_eye_points)

    # Right Eye Center: offset horizontally right and vertically up
    right_eye_points = _get_circle_points(
        cx=center_x + eye_offset_h, cy=center_y + eye_offset_v, 
        radius=eye_radius, 
        start_angle=0, end_angle=2 * math.pi, 
        num_points=num_points_per_shape // 4, # Fewer points needed for smaller eyes
        shape_label="Right Eye"
    )
    all_points.extend(right_eye_points)

    # 3. Generate Mouth (Arc)
    # Center the arc slightly lower than the face center
    mouth_center_y = center_y - 0.1
    # Angles for a smiling arc: from 210 degrees (7*pi/6) to 330 degrees (11*pi/6)
    start_angle = 7 * math.pi / 6
    end_angle = 11 * math.pi / 6

    mouth_points = _get_circle_points(
        cx=center_x, cy=mouth_center_y, 
        radius=mouth_radius, 
        start_angle=start_angle, end_angle=end_angle, 
        num_points=num_points_per_shape//4, 
        shape_label="Mouth"
    )
    all_points.extend(mouth_points)


    # Write all points to CSV
    try:
        with open(filename, mode='w', newline='') as file:
            writer = csv.writer(file)

            # Write the header row
            # writer.writerow(['X Coordinate', 'Y Coordinate', 'Shape'])

            for x, y, _ in all_points:
                # Write the coordinate row
                writer.writerow([f"{x:.6f}", f"{1-y:.6f}"])

        print(f"Generation complete. {len(all_points)} points saved successfully to {filename}.")

    except IOError as e:
        print(f"Error writing to file {filename}: {e}")


# --- Configuration ---
CENTER_X = 0.5
CENTER_Y = 0.5
HEAD_RADIUS = 0.45      # Max radius, keeps coordinates between 0.05 and 0.95
EYE_RADIUS = 0.04       # Radius of the eyes
EYE_OFFSET_H = 0.18     # Horizontal offset from center for eyes
EYE_OFFSET_V = 0.15     # Vertical offset (upwards) from center for eyes
MOUTH_RADIUS = 0.25     # Radius of the mouth arc
NUM_POINTS_PER_SHAPE = 100 # Points for head and mouth, half that for eyes (~250 total)
OUTPUT_FILENAME = "smiling_face_coordinates.csv" # Output file name

# Run the generation function
generate_smiling_face_coordinates(
    CENTER_X, CENTER_Y, 
    HEAD_RADIUS, EYE_RADIUS, 
    EYE_OFFSET_H, EYE_OFFSET_V, 
    MOUTH_RADIUS, 
    NUM_POINTS_PER_SHAPE, 
    OUTPUT_FILENAME
)
