<?php

/**
 * Additional common routines used by the autoconfig-script.
 * 
 * @version $Id: common_autoconfig.php,v 1.2 2003/11/10 12:22:26 schlabo Exp $
 * @author Andreas Jakl 
 * @copyright Andreas Jakl 2003
 * @package schlabo_autoconfig
 */

function print_subheadline($message)
{
	echo "<strong>$message</strong><br><br>\n";
}

function print_warning($message)
{
	echo "<span class=\"notok\">Warning</span> - $message<br>\n";
}

function print_error($message)
{
	echo "<span class=\"notok\">Error</span> - $message<br>\n";
	echo "<span class=\"notok\">Installation Halted</span><br><br>\n";
	basic_html_footer();
	exit;
}

function print_ok($message)
{
	echo "<span class=\"ok\">OK</span> - $message<br>\n";
}

function print_note($message)
{
	echo "<small>".$message."</small><br/><br/>\n";
}


function basic_html_header($pagetitle)
{
	global $config, $headers_printed;
	$headers_printed = 2;
	?>
<html>
<head>
<title>Mobile Adventure Engine - <?php echo $pagetitle; ?></title>
<style type="text/css">
<!--
.ok {
	color:green;
	font-weight: bold; 
}

.notok {
	color:red;
	font-weight: bold;
}
	
body {
	color:black;
	background:white;
	font-variant: normal;
  	font-style: normal;
	font-family: "Verdana", helvetica ,sans-serif;
	font-size: 10pt;
}


h1 {
	color:#009900; 
	font-weight: bold; 
  	font-size: 15pt;
	font-variant: normal;
  	font-style: normal;
	font-family: Verdana, Arial, Helvetica, sans-serif;
}

p { 
	font-variant: normal;
  	font-style: normal;
	font-family: Verdana, Arial, Helvetica, sans-serif;
	font-size: 10pt; 
}
	
	
a:link {
	color:#339933;
}
a:active {
	color:#33CC33;
}
a:visited {
	color:#2E892E;
}
a:hover {
	color:#66CC33;
	text-decoration: underline;
}
	
	
	

.headline {
	color:#FFC20D; 
	font-weight: bold; 
}
strong {
	font-style:bold;
	font-weight: bold; 
}
.small {
  	font-size: 8pt;
  	line-height: 10pt;
}
.title {
	color:#FFC20D; 
	font-weight: bold; 
  	font-size: 15pt;
}
.code {
	font-family: "Courier New", Courier, mono;
}
td { 
	font-variant: normal;
  	font-style: normal;
	font-family: "Verdana", helvetica ,sans-serif;
	font-size: 10pt; 
}
.trlight {
	background:#B8FF88;
}
		
.trdark {
	background:#CCFFAA; 
}





.inputfield_header {
	color:#009900; 
	font-weight: bold; 
	font-size: 8pt;
	line-height: 10pt;
	font-variant: normal;
	font-style: normal;
	font-family: Verdana, Arial, Helvetica, sans-serif;
}
input {
	font-family: Verdana, Arial, Helvetica, sans-serif;
	background:#F3FFCC;
	color: #000000;
	font-size: 12px;
}
select {
	font-family: Verdana, Arial, Helvetica, sans-serif;
	background:#F3FFCC;
	color: #000000;
	font-size: 12px;
}
textarea {
	font-family: Verdana, Arial, Helvetica, sans-serif;
	background:#F3FFCC;
	color: #000000;
	font-size: 12px;
}
input.button {
	background:#E1FFBF;
}
.tablebg {
	background:#FFFFFF;
}
.tabledark {
	background-color: #B8FF88;
}
.tablelight {
	background-color: #F0FFE6;
}
-->
</style>
</head>
<body>
<h1>Mobile Adventure Engine - <?php echo $pagetitle; ?></h1>
<?php
}

function basic_html_footer()
{
	echo <<<END
</body></html>
END;
}

?>