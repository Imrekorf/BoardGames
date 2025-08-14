#!/bin/bash

# This script checks if the code is formatted according to clang-format rules.
# It returns 0 if the code is formatted correctly, and 1 if it is not.
# Usage: ./clang-format-check.sh [file1] [file2] ...
# Exit immediately if a command exits with a non-zero status
set -e

# Check if at least one file is provided
if [ "$#" -eq 0 ]; then
    echo "Usage: $0 [file1] [file2] ..."
    exit 1
fi

# Loop through all provided files
for file in "$@"; do
    # Check if the file exists
    if [ ! -f "$file" ]; then
        echo "File not found: $file"
        exit 1
    fi

    # Run clang-format and check if the output is empty
    if ! clang-format -style=file "$file" | diff -q "$file" - > /dev/null; then
        echo "File $file is not formatted correctly."
        exit 1
    fi
done

echo "All files are formatted correctly."
# Exit with success status
exit 0