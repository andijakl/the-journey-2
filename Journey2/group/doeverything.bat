call abld.bat reallyclean all
cd ..\data
call dobitmaps.bat
cd ..\group
call bldmake bldfiles
call abld.bat makefile vc6
call abld.bat makefile wins
call abld.bat makefile armi
call abld.bat build wins udeb
pause