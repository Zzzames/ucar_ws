;; Auto-generated. Do not edit!


(when (boundp 'ucar_cam::Recognize)
  (if (not (find-package "UCAR_CAM"))
    (make-package "UCAR_CAM"))
  (shadow 'Recognize (find-package "UCAR_CAM")))
(unless (find-package "UCAR_CAM::RECOGNIZE")
  (make-package "UCAR_CAM::RECOGNIZE"))

(in-package "ROS")
;;//! \htmlinclude Recognize.msg.html


(defclass ucar_cam::Recognize
  :super ros::object
  :slots (_sum_yes _sum_not _sum_long _sum_short ))

(defmethod ucar_cam::Recognize
  (:init
   (&key
    ((:sum_yes __sum_yes) 0)
    ((:sum_not __sum_not) 0)
    ((:sum_long __sum_long) 0)
    ((:sum_short __sum_short) 0)
    )
   (send-super :init)
   (setq _sum_yes (round __sum_yes))
   (setq _sum_not (round __sum_not))
   (setq _sum_long (round __sum_long))
   (setq _sum_short (round __sum_short))
   self)
  (:sum_yes
   (&optional __sum_yes)
   (if __sum_yes (setq _sum_yes __sum_yes)) _sum_yes)
  (:sum_not
   (&optional __sum_not)
   (if __sum_not (setq _sum_not __sum_not)) _sum_not)
  (:sum_long
   (&optional __sum_long)
   (if __sum_long (setq _sum_long __sum_long)) _sum_long)
  (:sum_short
   (&optional __sum_short)
   (if __sum_short (setq _sum_short __sum_short)) _sum_short)
  (:serialization-length
   ()
   (+
    ;; uint8 _sum_yes
    1
    ;; uint8 _sum_not
    1
    ;; uint8 _sum_long
    1
    ;; uint8 _sum_short
    1
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; uint8 _sum_yes
       (write-byte _sum_yes s)
     ;; uint8 _sum_not
       (write-byte _sum_not s)
     ;; uint8 _sum_long
       (write-byte _sum_long s)
     ;; uint8 _sum_short
       (write-byte _sum_short s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; uint8 _sum_yes
     (setq _sum_yes (sys::peek buf ptr- :char)) (incf ptr- 1)
   ;; uint8 _sum_not
     (setq _sum_not (sys::peek buf ptr- :char)) (incf ptr- 1)
   ;; uint8 _sum_long
     (setq _sum_long (sys::peek buf ptr- :char)) (incf ptr- 1)
   ;; uint8 _sum_short
     (setq _sum_short (sys::peek buf ptr- :char)) (incf ptr- 1)
   ;;
   self)
  )

(setf (get ucar_cam::Recognize :md5sum-) "673291536730f096f68c555e988a0f63")
(setf (get ucar_cam::Recognize :datatype-) "ucar_cam/Recognize")
(setf (get ucar_cam::Recognize :definition-)
      "uint8 sum_yes
uint8 sum_not
uint8 sum_long
uint8 sum_short

")



(provide :ucar_cam/Recognize "673291536730f096f68c555e988a0f63")


