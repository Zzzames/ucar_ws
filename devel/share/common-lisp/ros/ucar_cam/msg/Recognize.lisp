; Auto-generated. Do not edit!


(cl:in-package ucar_cam-msg)


;//! \htmlinclude Recognize.msg.html

(cl:defclass <Recognize> (roslisp-msg-protocol:ros-message)
  ((sum_yes
    :reader sum_yes
    :initarg :sum_yes
    :type cl:fixnum
    :initform 0)
   (sum_not
    :reader sum_not
    :initarg :sum_not
    :type cl:fixnum
    :initform 0)
   (sum_long
    :reader sum_long
    :initarg :sum_long
    :type cl:fixnum
    :initform 0)
   (sum_short
    :reader sum_short
    :initarg :sum_short
    :type cl:fixnum
    :initform 0))
)

(cl:defclass Recognize (<Recognize>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <Recognize>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'Recognize)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name ucar_cam-msg:<Recognize> is deprecated: use ucar_cam-msg:Recognize instead.")))

(cl:ensure-generic-function 'sum_yes-val :lambda-list '(m))
(cl:defmethod sum_yes-val ((m <Recognize>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader ucar_cam-msg:sum_yes-val is deprecated.  Use ucar_cam-msg:sum_yes instead.")
  (sum_yes m))

(cl:ensure-generic-function 'sum_not-val :lambda-list '(m))
(cl:defmethod sum_not-val ((m <Recognize>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader ucar_cam-msg:sum_not-val is deprecated.  Use ucar_cam-msg:sum_not instead.")
  (sum_not m))

(cl:ensure-generic-function 'sum_long-val :lambda-list '(m))
(cl:defmethod sum_long-val ((m <Recognize>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader ucar_cam-msg:sum_long-val is deprecated.  Use ucar_cam-msg:sum_long instead.")
  (sum_long m))

(cl:ensure-generic-function 'sum_short-val :lambda-list '(m))
(cl:defmethod sum_short-val ((m <Recognize>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader ucar_cam-msg:sum_short-val is deprecated.  Use ucar_cam-msg:sum_short instead.")
  (sum_short m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <Recognize>) ostream)
  "Serializes a message object of type '<Recognize>"
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'sum_yes)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'sum_not)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'sum_long)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'sum_short)) ostream)
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <Recognize>) istream)
  "Deserializes a message object of type '<Recognize>"
    (cl:setf (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'sum_yes)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'sum_not)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'sum_long)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'sum_short)) (cl:read-byte istream))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<Recognize>)))
  "Returns string type for a message object of type '<Recognize>"
  "ucar_cam/Recognize")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'Recognize)))
  "Returns string type for a message object of type 'Recognize"
  "ucar_cam/Recognize")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<Recognize>)))
  "Returns md5sum for a message object of type '<Recognize>"
  "673291536730f096f68c555e988a0f63")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'Recognize)))
  "Returns md5sum for a message object of type 'Recognize"
  "673291536730f096f68c555e988a0f63")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<Recognize>)))
  "Returns full string definition for message of type '<Recognize>"
  (cl:format cl:nil "uint8 sum_yes~%uint8 sum_not~%uint8 sum_long~%uint8 sum_short~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'Recognize)))
  "Returns full string definition for message of type 'Recognize"
  (cl:format cl:nil "uint8 sum_yes~%uint8 sum_not~%uint8 sum_long~%uint8 sum_short~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <Recognize>))
  (cl:+ 0
     1
     1
     1
     1
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <Recognize>))
  "Converts a ROS message object to a list"
  (cl:list 'Recognize
    (cl:cons ':sum_yes (sum_yes msg))
    (cl:cons ':sum_not (sum_not msg))
    (cl:cons ':sum_long (sum_long msg))
    (cl:cons ':sum_short (sum_short msg))
))
