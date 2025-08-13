
(cl:in-package :asdf)

(defsystem "ucar_cam-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "Recognize" :depends-on ("_package_Recognize"))
    (:file "_package_Recognize" :depends-on ("_package"))
  ))