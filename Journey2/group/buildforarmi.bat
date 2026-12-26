call bldmake bldfiles
call abld.bat build armi urel
cd..
cd install
call makejourney2sis.bat
pause
