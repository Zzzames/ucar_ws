#!/usr/bin/env python
# coding=utf-8
import cv2
import numpy as np
import utils_paths
def hair():
	kernel=np.float32([[1,1,1],
		            [1,1,1],
		            [1,1,1]])
	sum_long=0
	sum_short=0
	imagePaths = sorted(list(utils_paths.list_images("/home/ucar/ucar_ws/src/ucar_cam/scripts/take_photo/")))
	for  (ii,p) in enumerate(imagePaths[0:]):
		img = cv2.imread(p)
		#img_resize=cv2.resize(img,None,fx=3,fy=3)
		#img_resize=cv2.resize(img,None,fx=0.2,fy=0.2)
		img_resize=img
		gray = cv2.cvtColor(img_resize,cv2.COLOR_BGR2GRAY)#将图片转化成灰度
		face_cascade = cv2.CascadeClassifier("haarcascade_frontalface_alt2.xml")
		face_cascade.load('/home/ucar/ucar_ws/src/ucar_cam/scripts/haarcascade_frontalface_alt2.xml')  #一定要告诉编译器文件所在的具体位置
		faces = face_cascade.detectMultiScale(gray, 1.3, 5)
		i=1
		hair_Area=0
		for (x,y,w,h) in faces :
			target='long hair'
			image =gray[max(0,y-int(h/2)):y+int(27*h/20),x-int(w/4):x+int(5*w/4)]
			image_original =img_resize[max(0,y-int(h/2)):y+int(27*h/20),x-int(w/4):x+int(5*w/4)]
			#print('image_original.shape',image_original.shape)
			#cv2.imshow("image_original"+str(i), image_original)
			ret, dst = cv2.threshold(image, 80, 255, cv2.THRESH_BINARY)
			#cv2.imshow('threshold',dst)
			dst = cv2.morphologyEx(dst,cv2.MORPH_CLOSE,kernel )
			dst = cv2.morphologyEx(dst,cv2.MORPH_CLOSE,kernel )
			erosion = cv2.erode(dst,kernel,iterations = 2)
			#erosion = cv2.dilate(dst,kernel,iterations = 2)      #膨胀不行dilation
			#cv2.imshow("erosion"+str(i), erosion)
			i+=1
			erosion=~erosion
			contours, hierarchy = cv2.findContours(erosion,cv2.RETR_LIST, cv2.CHAIN_APPROX_SIMPLE)
			sel_contours = []
			MaskImg = np.zeros_like(erosion)
			for index, contour in enumerate(contours):
				Area = cv2.contourArea(contour)
				if Area > 2000:
					sel_contours.append(contour)
					cv2.drawContours(MaskImg, [contour], -1, 255, cv2.FILLED)
					#cv2.imshow('result',MaskImg)
					#print(Area)
					hair_Area  = hair_Area +Area
					rate= hair_Area/(image_original.shape[0]*image_original.shape[1])
				
			a=np.zeros((1,MaskImg.shape[1]),int)
			s=0
			for i1 in range(int(MaskImg.shape[0]/20*6)):
			    
			    s=MaskImg.shape[0]-i1-1
			    b=MaskImg[s:s+1,:]
			    if not (a-b).any()  :
				    target='short hair'
				    sum_short+=1
				    #print(i1)
				    break
			if target=='long hair' :
				sum_long+=1
			print(p+ ':'+ target)
	#print('头发面积为:',hair_Area)
	#print('总面积为:',image_original.shape[0]*image_original.shape[1])
	#print('比值为:',rate)
	#print('Long hair have ',sum_long)
	#print('short hair have ',sum_short)
	return sum_long , sum_short

