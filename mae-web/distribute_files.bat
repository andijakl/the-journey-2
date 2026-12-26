REM copy j2gt_*.mae Q:\Epoc32\Wins\c\system\Apps\Mae\
REM copy j2gt_*.sql Q:\Epoc32\Wins\c\system\Apps\Mae\

copy j2gt_*.mae C:\Symbian\6.1\Series60\Epoc32\wins\c\system\Apps\Mae\
copy j2gt_*.sql C:\Symbian\6.1\Series60\Epoc32\wins\c\system\Apps\Mae\

REM ---------------------------------------------
REM CHECK CARE IF THESE FILES ARE REALLY EQUAL!!!
cmp GameTextDefines_eng.h GameTextDefines_ger.h

REM copy GameTextDefines_eng.h Q:\dev\Journey2\inc\GameTextDefines.h
copy GameTextDefines_eng.h C:\Symbian\dev\Journey2\inc\GameTextDefines.h
pause
