import cv2
from ultralytics import YOLO
import requests
import time

# ================= CONFIG =================
ESP_IP = "http://10.xxx.xxx.xxx" #your esp IP
STREAM_URL = "http://10.xxx.xxx.xx:81/stream"  #Your Esp 82 IP 
SEND_DELAY = 0.04
THRESHOLD = 15

FRAME_W = 640
FRAME_H = 480

# SMOOTHING
alpha = 0.25

# ================= INIT =================
cap = cv2.VideoCapture(STREAM_URL)

session = requests.Session()

prev_x = FRAME_W // 2
prev_y = FRAME_H // 2

smooth_x = FRAME_W // 2
smooth_y = FRAME_H // 2

# ================= LOOP =================
while True:

    ret, frame = cap.read()

    if not ret:
        print("No frame")
        continue

    frame = cv2.resize(frame, (FRAME_W, FRAME_H))

    results = model(frame, imgsz=320)

    largest_area = 0
    best_box = None

    # ===== FIND LARGEST PERSON =====
    for r in results:

        for box in r.boxes:

            cls = int(box.cls[0])

            if cls == 0 and float(box.conf[0]) > 0.5:

                x1, y1, x2, y2 = map(int, box.xyxy[0])

                area = (x2 - x1) * (y2 - y1)

                if area > largest_area:

                    largest_area = area
                    best_box = (x1, y1, x2, y2)

    # ===== PERSON FOUND =====
    if best_box:

        x1, y1, x2, y2 = best_box

        cx = (x1 + x2) // 2
        cy = (y1 + y2) // 2

        # ===== SMOOTHING =====
        smooth_x = int((1 - alpha) * smooth_x + alpha * cx)
        smooth_y = int((1 - alpha) * smooth_y + alpha * cy)

        # ===== SEND ONLY IF CHANGED ====
            try:

                url = f"{ESP_IP}/cmd?c={smooth_x},{smooth_y}"

                session.get(url, timeout=0.3)

                print(f"Sent: {smooth_x},{smooth_y}")

                prev_x = smooth_x
                prev_y = smooth_y

            except Exception as e:

                print("ESP Error:", e)

        # ===== DRAW =====
        cv2.rectangle(frame, (x1, y1), (x2, y2), (0,255,0), 2)

        cv2.circle(frame, (smooth_x, smooth_y), 5, (0,0,255), -1)

    # ===== FRAME CENTER =====
    cv2.circle(frame, (320,240), 5, (255,0,0), -1)

    cv2.imshow("YOLO Tracking", frame)

    time.sleep(SEND_DELAY)

    if cv2.waitKey(1) == 27:
        break

cap.release()
cv2.destroyAllWindows()