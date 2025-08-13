#!/usr/bin/env python
# coding=utf-8
import cv2
import time
import rospy
from std_msgs.msg import Int8

def Callback(msg):
		global shot		
		shot=msg.data
		rospy.loginfo("received value is: %f",msg.data); 

def take_piture():
	global shot	
	rospy.init_node('take_photo')

	shot_sub = rospy.Subscriber("take_photo",Int8,Callback)

	cap = cv2.VideoCapture(0)

	i = 0


	while(1):
		ret,frame = cap.read()
		frame = cv2.flip(frame,1)
		cv2.imshow('cap',frame)
		key = cv2.waitKey(1)
		if shot==1:
			filename = './take_photo'+'data' + '_' + str(i) + '.jpg'
			cv2.imwrite(filename, frame)
			i = i + 1
			time.sleep(1)
		if i>3 :
			exit(0)
	cap.release()
	cv2.destroyAllWindows()
	
	rospy.spin()
