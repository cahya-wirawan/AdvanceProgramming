#!/usr/bin/env python3
import cgi
import os
import sys
import json

# Define the directory to store uploads
UPLOAD_DIR = '/tmp'

# Ensure the upload directory exists
if not os.path.isdir(UPLOAD_DIR):
    os.makedirs(UPLOAD_DIR)

# Set headers for JSON response
print("Content-Type: application/json")
print()

response = {}

try:
    form = cgi.FieldStorage()
    if "csvfile" in form:
        fileitem = form["csvfile"]

        # Check if a file was uploaded
        if fileitem.filename:
            # For simplicity and consistency, always save the uploaded file as 'points.csv'
            # This makes it easy for the C++ backend to find and use it.
            save_filename = 'points.csv'
            filepath = os.path.join(UPLOAD_DIR, save_filename)
            
            # Write the file content
            with open(filepath, 'wb') as f:
                f.write(fileitem.file.read())
            
            response['status'] = "success"
            response['message'] = f"File '{fileitem.filename}' uploaded and saved as {save_filename} in {UPLOAD_DIR}."
        else:
            response['status'] = "error"
            response['message'] = "No file was selected for upload."
    else:
        response['status'] = "error"
        response['message'] = "Invalid request: 'csvfile' field not found in form."

except Exception as e:
    response['status'] = "error"
    response['message'] = f"A server error occurred: {e}"
    # Write the actual exception to stderr for debugging (will appear in Apache's error log)
    print(f"Upload Script Error: {e}", file=sys.stderr)

# Print the JSON response
print(json.dumps(response))
