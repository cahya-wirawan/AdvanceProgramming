#!/usr/bin/python3

import random
import os
import json

simulation_steps = []
confirmed_hull_edges = []

# A simple class to represent a 2D point.
class Point:
    def __init__(self, x, y, id=None):
        self.x = x
        self.y = y
        self.id = id

    def __repr__(self):
        return f"({self.x}, {self.y})"

    def to_dict(self):
        """Return a JSON-serializable representation of the point."""
        return {"id": self.id, "x": self.x, "y": self.y}

# Calculates the signed distance from a point p2 to the line formed by p0 and p1.
# A positive value means p2 is to the "left" of the directed line from p0 to p1,
# a negative value means it's to the "right", and zero means it's on the line.
def get_signed_distance(p0, p1, p2):
    return (p1.x - p0.x) * (p2.y - p0.y) - (p1.y - p0.y) * (p2.x - p0.x)

# Recursively finds the points on the convex hull.
# 'points' is the set of points to consider.
# 'p_a' and 'p_b' are the endpoints of the current line segment.
# 'convex_hull' is the list to which hull points are added.
def quickhull_recursive(points, p_a, p_b, convex_hull):
    if not points:
        confirmed_hull_edges.append((p_a.id, p_b.id))
        # { type: 'base_case', points: [...allPoints], line: [p1, p2], explanation: `No points left in this partition. This edge is now part of the hull.`, confirmedHullEdges: [...confirmedHullEdges] }
        simulation_steps.append(
            {
                "type": 'base_case',
                "line": [p_a.id, p_b.id],
                "explanation": "No points left in this partition. This edge is now part of the hull.",
                "confirmedHullEdges": confirmed_hull_edges.copy()
            }
        )
        return
    # { type: 'find_farthest_start', points: [...allPoints], candidate_ids: pointSet.map(p => p.id), line: [p1, p2], explanation: `Find farthest point in the current partition.`, confirmedHullEdges: [...confirmedHullEdges] }
    simulation_steps.append(
        {
            "type": 'find_farthest_start',
            "candidate_ids": [p.id for p in points],
            "line": [p_a.id, p_b.id],
            "explanation": "Find farthest point in the current partition.",
            "confirmedHullEdges": confirmed_hull_edges.copy()
        }
    )
    # Find the point p_c that is furthest from the line p_a p_b.
    max_dist = 0.0
    furthest_point = None

    for point in points:
        dist = abs(get_signed_distance(p_a, p_b, point))
        if dist > max_dist:
            max_dist = dist
            furthest_point = point

    # { type: 'found_farthest', points: [...allPoints], farthest_id: farthestPoint.id, line: [p1, p2], explanation: `Farthest point found. Add it to the hull.`, confirmedHullEdges: [...confirmedHullEdges] }
    simulation_steps.append(
        {
            "type": 'found_farthest',
            "farthest_id": furthest_point.id if furthest_point is not None else None,
            "line": [p_a.id, p_b.id],
            "explanation": "Farthest point found. Add it to the hull.",
            "confirmedHullEdges": confirmed_hull_edges.copy()
        }
    )
    if furthest_point:
        # Add the furthest point to the convex hull.
        convex_hull.append(furthest_point)

        # Partition the remaining points into two subsets:
        # S1: points to the left of the line p_a p_c.
        # S2: points to the left of the line p_c p_b.
        s1 = []
        s2 = []

        for point in points:
            # A point is on the "left" if the signed distance is positive.
            if get_signed_distance(p_a, furthest_point, point) > 0.0:
                s1.append(point)
            if get_signed_distance(furthest_point, p_b, point) > 0.0:
                s2.append(point)

        # { type: 'recurse', points: [...allPoints], line1: [p1, farthestPoint], line2: [farthestPoint, p2], s1_ids: s1_new.map(p => p.id), s2_ids: s2_new.map(p => p.id), explanation: `Recurse on the two new partitions.`, confirmedHullEdges: [...confirmedHullEdges] }
        simulation_steps.append(
            {
                "type": 'recurse',
                "line1": [p_a.id, furthest_point.id],
                "line2": [furthest_point.id, p_b.id],
                "s1_ids": [p.id for p in s1],
                "s2_ids": [p.id for p in s2],
                "explanation": "Recurse on the two new partitions.",
                "confirmedHullEdges": confirmed_hull_edges.copy()
            }
        )
        # Recursively find the convex hull for the two subsets.
        quickhull_recursive(s1, p_a, furthest_point, convex_hull)
        quickhull_recursive(s2, furthest_point, p_b, convex_hull)

# The main function to find the convex hull using the Quickhull algorithm.
def quickhull(points):
    if len(points) <= 3:
        return points

    convex_hull = []
    simulation_steps.append(
        { 
            "type": 'start',
            # store serializable dicts instead of Point objects
            "points": [p.to_dict() for p in points],
            "explanation": f"Generated {len(points)} random points."
        })
    # Find the points with the minimum and maximum x-coordinates.
    # In case of a tie in x-coordinates, use y-coordinates to break the tie.
    min_x_point = min(points, key=lambda p: (p.x, p.y))
    max_x_point = max(points, key=lambda p: (p.x, p.y))

    convex_hull.append(min_x_point)
    convex_hull.append(max_x_point)
    # { type: 'find_extremes', points: [...localPoints], line: [minPt, maxPt], explanation: `Find points with minimum and maximum X coordinates.`, confirmedHullEdges: [] }
    simulation_steps.append(
        {
            "type": 'find_extremes',
            "line": [min_x_point.id, max_x_point.id],
            "explanation": "Find points with minimum and maximum X coordinates.",
            "confirmedHullEdges": []
        }
    )
    # Partition the points into two sets based on the line from min_x_point to max_x_point.
    s1 = []
    s2 = []

    for point in points:
        dist = get_signed_distance(min_x_point, max_x_point, point)
        if dist > 0.0:
            s1.append(point)
        elif dist < 0.0:
            s2.append(point)
    # { type: 'partition', points: [...localPoints], line: [minPt, maxPt], s1_ids: s1.map(p => p.id), s2_ids: s2.map(p => p.id), explanation: `Partition points into two sets.`, confirmedHullEdges: [] }
    simulation_steps.append(
        {
            "type": 'partition',
            "line": [min_x_point.id, max_x_point.id],
            "s1_ids": [ p.id for p in s1 ],
            "s2_ids": [ p.id for p in s2 ],
            "explanation": "Partition points into two sets.",
            "confirmedHullEdges": []
        }
    )
    # Recursively find the hull for each subset.
    quickhull_recursive(s1, min_x_point, max_x_point, convex_hull)
    quickhull_recursive(s2, max_x_point, min_x_point, convex_hull)

    # Sort the convex hull points to ensure a consistent output order.
    convex_hull.sort(key=lambda p: (p.x, p.y))
    # { type: 'end', points: [...localPoints], hull: getFinalHullPath(localPoints, finalHullPointIDs), explanation: `Algorithm complete.`}
    simulation_steps.append(
        {
            "type": 'end',
            "hull": [p.id for p in convex_hull],
            "explanation": "Algorithm complete."
        }
    )

    return convex_hull

if __name__ == "__main__":
    points = []
    query_string = os.getenv("QUERY_STRING")
    num_points = 10
    seed = -1
    random_points = True
    x_min, x_max = 0, 10
    y_min, y_max = 0, 10

    if query_string:
        params = dict(param.split('=') for param in query_string.split('&'))
        num_points = int(params.get("num_points", 10))
        seed = int(params.get("seed", -1))
        random_points = True if params.get("random_points", "true") == "true" else False
        x_min = float(params.get("x_min", 0))
        x_max = float(params.get("x_max", 1))
        y_min = float(params.get("y_min", 0))
        y_max = float(params.get("y_max", 1))

    if not random_points:
        # Load points from points.csv
        with open("/tmp/points.csv", "r") as f:
            lines = f.readlines()
            for i, line in enumerate(lines):
                x_str, y_str = line.strip().split(',')
                x = float(x_str)
                y = float(y_str)
                points.append(Point(x, y, i))
    else:
        # Generate random points
        if seed != -1:
            random.seed(seed)
        for i in range(num_points):
            x = random.uniform(x_min, x_max)
            y = random.uniform(y_min, y_max)
            points.append(Point(x, y, i))
    #print("Input points:", len(points))

    convex_hull = quickhull(points)

    #print("Convex hull points:")
    #for point in convex_hull:
    #    print(point)

    print("Content-type: application/json\n\n")
    # print the simulation steps as JSON
    print(json.dumps(simulation_steps))
