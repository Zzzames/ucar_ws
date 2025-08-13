#!/usr/bin/env python
# coding=utf-8
import cv2
import numpy as np
import utils_paths
def glass() :
	# 标签文件处理
	sum_yes = 0
	sum_not = 0
	rows = open("/home/ucar/ucar_ws/src/ucar_cam/scripts/synset_words.txt").read().strip().split("\n")
	classes = [r[r.find(" ") + 1:].split(",")[0] for r in rows]

	# Caffe所需配置文件
	net = cv2.dnn.readNetFromCaffe("/home/ucar/ucar_ws/src/ucar_cam/scripts/bvlc_googlenet.prototxt","/home/ucar/ucar_ws/src/ucar_cam/scripts/bvlc_googlenet.caffemodel")

	imagePaths = sorted(list(utils_paths.list_images("/home/ucar/ucar_ws/src/ucar_cam/scripts/take_photo/")))
	face_cascade = cv2.CascadeClassifier("haarcascade_frontalface_alt2.xml")
	face_cascade.load('/home/ucar/ucar_ws/src/ucar_cam/scripts/haarcascade_frontalface_alt2.xml')

	for  (iii,p) in enumerate(imagePaths[0:]):
		faces = None
		img = cv2.imread(p)
		img=cv2.resize(img,None,fx=3,fy=3)
		gray = cv2.cvtColor(img,cv2.COLOR_BGR2GRAY)#将图片转化成灰度

		faces = face_cascade.detectMultiScale(gray, 1.3, 5)
		if faces is not None :
			for (x,y,w,h) in faces :
				frame = cv2.rectangle(img,(x,y),(x+w,y+h),(255,0,0),2)
				image =img[y-5:y+h+5,x-5:x+w+5]
				    
				# 图像数据预处理
				resized = cv2.resize(image, (224, 224))
				# image scalefactor size mean swapRB
				blob = cv2.dnn.blobFromImage(resized, 1, (224, 224), (104, 117, 123))
				#print("First Blob: {}".format(blob.shape))

				# 得到预测结果
				net.setInput(blob)
				preds = net.forward()

				# 排序，取分类可能性最大的
				idx = np.argsort(preds[0])[::-1][0]
				text = "Label: {}, {:.2f}%".format(classes[idx],preds[0][idx] * 100)
				if classes[idx]=='sunglass':
					cv2.putText(img, text, (5, 25),  cv2.FONT_HERSHEY_SIMPLEX,0.7, (0, 0, 255), 2)    
					sum_yes+=1   
					print(p+':'+'there is glasses')  
				else :
					sum_not+=1
					print(p+':'+'''there isn't glasses''')
				#cv2.imshow("img"+str(iii), img)
					
	print('glasses have ',sum_yes)
	print('''glasses haven't ''',sum_not)
	return sum_yes,sum_not
    

