import sys
import cv2

if (len(sys.argv) < 3):
    print("Expected input: python3 edge.py input.png output.png")
    exit
    # Load the image
infile = sys.argv[1]
img = cv2.imread(infile)

    # Convert to grayscale
gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)

    # Apply Gaussian blur
blurred = cv2.GaussianBlur(gray, (5, 5), 0)

    # Apply Canny edge detector
edges = cv2.Canny(blurred, 50, 150) # Adjust thresholds as needed

    # Display the result
outfile = sys.argv[2]
cv2.imwrite(outfile, edges)
cv2.waitKey(0)
cv2.destroyAllWindows()