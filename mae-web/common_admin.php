<?php

/**
 * Common routines used by all admin-scripts
 * 
 * @version $Id: common_admin.php,v 1.6 2004/09/12 14:47:11 schlabo Exp $
 * @author Andreas Jakl 
 * @copyright Andreas Jakl 2003
 * @package schlabo_admin
 */

session_start();
$headers_printed = 0;
$hidemenu = 0;
$db_connection = 0;

require("config_db.php");
require_once("common_general.php");

$user[] = '';

/**
 * Checks login and calls login-routines if necessary.
 * 
 * @return string Returns the action, gotten from the $_REQUEST-array.
 */
function prepare_actions()
{
    $action = (isset($_REQUEST['action'])) ? $_REQUEST['action'] : "";
    // Either log the user in or display login-form
    if ($action == "do_login") {
        require_once("admin_login.php");
        do_login();
    } elseif (($action == "login") || ($action == "")) {
        require_once("admin_login.php");
        login_form();
    } 
    switch ($action) {
        case 'logout':
            check_login(0);
            require_once("admin_login.php");
            logout(0);
            break;
        case 'logout_cookies':
            require_once("admin_login.php");
            logout(1);
            break;
        case 'password_recovery_form':
            require_once("admin_login.php");
            password_recovery_form();
            break;
        case 'password_recovery':
            require_once("admin_login.php");
            password_recovery();
            break;
        default: 
            // Check login with redirection to login-page if not successful
            check_login(1);
    } 
    return $action;
} 

/**
 * Checks if the user is logged in. If yes, assigns all information to $user[].
 * 
 * @param int $redirect_to_login If set to 1, forwards to routine for displaying the 
 * login-form if the user isn't logged in.
 * If set to 0, returns false if the user isn't logged in.
 * @return bool true if the user is logged in.
 * false if $redirect_to_login is 0 and user isn't logged in.
 */

function check_login($redirect_to_login)
{
    global $user;

    if (isset($_SESSION['schlabo_users_id']) && isset($_SESSION['schlabo_username']) && isset($_SESSION['schlabo_pwd'])) { // Session is still existing, get login-data from there
        $user['id'] = $_SESSION['schlabo_users_id'];
        $user['name'] = $_SESSION['schlabo_username'];
        $user['pwd'] = $_SESSION['schlabo_pwd'];
        $user['rights_general'] = $_SESSION['schlabo_r_general'];
        $user['rights_users'] = $_SESSION['schlabo_r_users'];
        $user['rights_dl'] = $_SESSION['schlabo_r_dl'];
        $user['rights_ig'] = $_SESSION['schlabo_r_ig'];
        $user['rights_sp'] = $_SESSION['schlabo_r_sp'];
        $user['rights_potd'] = $_SESSION['schlabo_r_potd'];
        /**
         * for ($count=0;$count<6;$count++) {
         * $user["rights_$count"] = $_SESSION["schlabo_rights_$count"];
         * }
         */
        if ($redirect_to_login == 1) {
            if ((S_CURRENT == S_ADMIN && $user["rights_general"] == 0) || (S_CURRENT == S_ADMIN_USERS && $user["rights_users"] == 0) ||
                    (S_CURRENT == S_POTD && $user["rights_potd"] == 0) || (S_CURRENT == S_IG && $user["rights_ig"] == 0) ||
                    (S_CURRENT == S_SP && $user["rights_sp"] == 0) || (S_CURRENT == S_DL && $user["rights_dl"] == 0)) {
                global $hidemenu, $config;
                $hidemenu = 1;
                showerror("You don't have access to the ".strtoupper(S_CURRENT_NAME)."-script. Please contact <a href=\"mailto:" . $config['email_address'] . "\">the owner of the site</a> if you have questions.", "No Permission");
            } 
        } 
        return true;
    } 
    if ($redirect_to_login == 1) {
        require_once("admin_login.php");
        login_form();
    } 
    return false;
} 


/**
 * Prints an element for the navigation bar.
 * 
 * @param string $title text to display for the link.
 * @param string $link URL of the link target.
 */
function navmenu_print_element($title, $link)
{
    global $config;
    echo "<tr><td width=\"8\"><img src=\"" . $config['images_url'] . "arrow.gif\" width=\"4\" height=\"7\" alt=\"&gt;\"></td><td width=\"100\">&nbsp;";
    echo "<a href=\"$link\">$title</a></td></tr>\n";
} 

/**
 * Displays the page title.
 * 
 * Basically consists of the title as headline and a short description 
 * of what can be done on this page.
 * 
 * @param string $pagetitle title of the page
 * @param string $pagedescription a short description of the page.
 */
function page_title($pagetitle, $pagedescription = "")
{
    echo "<h1>$pagetitle</h1>\n";
    echo "<p>$pagedescription</p>\n";
} 

/**
 * Displays a headline in the page.
 * 
 * @param string $headline text for the headline.
 */
function page_headline($headline)
{
    echo "<p><span class=\"headline\">$headline</span><br><hr noshade>\n";
} 

/**
 * Displays a text in the inputfield_header style. If text is empty,
 * doesn't display anything.
 *
 * @param string $text text to display in the inputfield_header-style.
 * @param int $newline default (1): add a newline-tag after the headline
 * 0: do not add a newline-tag after the headline
 */
function print_input_header($text, $newline = 1)
{
	if ($text != "") {
    	echo "<span class=\"inputfield_header\">".$text.":</span>";
    	if ($newline == 1) {
    		echo "<br>\n";
    	}
    }
}

/**
 * Prints a checkbox along with a description.
 * 
 * @param string $name name of the checkbox
 * @param string $text text to display after the checkbox. 
 * Seperated from the checkbox by &nbsp, followed by a new line-tag.
 * @param int $checked if 1: checked, if 0: not checked
 * @param int $clickable if 1: clickable, if 0: disabled
 */
function print_input_checkbox($name, $text, $checked, $clickable)
{
    echo "<input type=\"checkbox\" name=\"$name\"";
    if ($checked == 1) {
        echo " checked";
    } 
    if ($clickable == 0) {
        echo " disabled";
    } 
    echo " class=\"tablebg\" value=\"on\">&nbsp;$text<br>\n";
} 

/**
 * Prints a text input field along with an optional title.
 * 
 * @param string $name name of the input field
 * @param string $text caption of the text box.
 * If set, displays the caption in an extra line above the input box, 
 * using the inputfield_header-style.
 * @param mixed $default default value of textbox
 * @param int $maxlength the maxlength of the textbox
 * @param int $size the size of the textbox
 */
function print_input_text($name, $text = "", $default = "", $maxlength = 100, $size = 40)
{
    print_input_header($text);
    echo "<input type=\"text\" name=\"$name\" value=\"" . htmlspecialchars($default) . "\" size=\"$size\" maxlength=\"$maxlength\"><br><br>\n";
} 

/**
 * Prints a textarea with an optional title.
 * 
 * @param string $name name of the textarea
 * @param string $text caption of the textarea.
 * If set, displays the caption in an extra line above the textarea,
 * using the inputfield_header-style.
 * @param mixed $default default text.
 * @param int $cols columns of the textarea
 * @param int $rows rows of the textarea
 * @param int $maxlength maximum length of the textarea
 */
function print_input_textarea($name, $text = "", $default = "", $cols, $rows, $maxlength = 500)
{
    print_input_header($text);
    echo "<textarea name=\"$name\" cols=\"$cols\" rows=\"$rows\" maxlength=\"$maxlength\">" . htmlspecialchars($default) . "</textarea><br><br>\n";
} 

/**
 * Prints a radio button with an optional text.
 * 
 * @param string $name name of the radio button.
 * @param mixed $value value of the radio button.
 * @param string $text caption of the radio button.
 * @param int $checked if 1: checked. if 0: not checked
 * @param int $clickable if 1: clickable. if 0: not clickable
 */
function print_input_radio($name, $value, $text, $checked, $clickable)
{
    echo "<input type=\"radio\" name=\"$name\" value=\"$value\"";
    if ($checked == 1) {
        echo " checked";
    } 
    if ($clickable == 0) {
        echo " disabled";
    } 
    echo " class=\"tablebg\">&nbsp;$text<br>\n";
} 

/**
 * Prints a hidden input field.
 * 
 * @param string $name name of the hidden input field.
 * @param mixed $value value of the hidden input field.
 */
function print_input_hidden($name, $value)
{
    echo "<input type=\"hidden\" name=\"$name\" value=\"" . htmlspecialchars($value) . "\">\n";
} 

/**
 * Prints a submit-button.
 * Name is automatically set to the value, dots (".") are stripped out.
 * 
 * @param string $value name and value of the submit button.
 */
function print_input_submit($value)
{
    $name = str_replace(array("."," "), "", $value);
    echo "<input type=\"submit\" name=\"$name\" value=\"$value\" class=\"button\">\n";
} 

/**
 * Prints the opening tag for a select-input box.
 *
 * @param string $name name of the select input box.
 * @param int $size size of the input box. If not specified, it will not
 * be added to the tag.
 * @param string $onchange_function java-script-function to call for the onchange-event.
 * javascript:... will be added automatically. If not specified, the onchange-attribute
 * will not be added to the tag.
 */
function print_input_select_start($name, $text = "", $size = 0, $onchange_function = "")
{
    print_input_header($text);
	echo '<select name="'.$name.'"';
	if ($size > 0) { echo ' size="'.$size.'"'; }
	if ($onchange_function != "") { echo ' onChange="javascript:'.$onchange_function.'"'; }
	echo ">\n";
}

/**
 * Prints the closing tag of a select-input box.
 *
 * @param int $add_1_newline_2_nbsp default or 0: add nothing after tag.
 * 1: add two new lines (br-tags) after tag.
 * 2: add unbreakable space nbsp after tag.
 */
function print_input_select_end($add_1_newline_2_nbsp = 0)
{
	echo '</select>';
	switch($add_1_newline_2_nbsp) {
		case 0:
			echo "\n";
			break;
		case 1:
			echo "<br><br>\n";
			break;
		case 2:
			echo "&nbsp;";
			break;
	}
}

/**
 * Prints an option for a select-input box.
 * 
 * @param mixed $value value of this option.
 * @param mixed $text text for this option.
 * @param mixed $selectedvalue if equal to $value, this option is selected.
 */
function print_input_option($value, $text, $selectedvalue)
{
    echo "<option value=\"$value\"";
    if ($value == $selectedvalue) {
        echo " selected";
    } 
    echo ">$text</option>\n";
} 

/**
 * Prints a small table containing a submit and a cancel-button.
 * 
 * @param string $submittext name and value of the submit-button.
 * @param string $cancellink link for the cancel action.
 * @param string $cancelaction action of the link for the cancel action.
 */
function print_input_submit_cancel($submittext, $cancellink, $cancelaction)
{
    echo "<table border=\"0\"><tr><td valign=\"top\">";
    print_input_submit($submittext);
    echo "</td></form><form action=\"{$cancellink}?action=$cancelaction\" method=\"post\"><td valign=\"top\">";
    print_input_submit("Cancel");
    echo "</td></form></tr></table>";
} 

/**
 * Displays a linked small icon.
 * 
 * @param string $linktarget full URL of the link target.
 * @param string $alttext alt text of the image
 * @param string $icon filename of the icon-file.
 * The file has to be located in the images_url-directory of the global configuration.
 */
function print_image_link($linktarget, $alttext, $icon)
{
    global $config;
    echo "<a href=\"$linktarget\"><img src=\"" . $config['images_url'] . $icon . "\" width=\"15\" height=\"15\" alt=\"$alttext\" border=\"0\"></a>&nbsp;";
} 

/**
 * Displays a linked icon along with a text on the right side.
 * 
 * @param string $linktarget full URL of the link target.
 * @param string $linktext text of the link & alt text of the image
 * @param string $icon filename of the icon-file.
 * The file has to be located in the images_url-directory of the global configuration.
 */
function print_full_image_link($linktarget, $linktext, $icon)
{
    global $config;
    print_image_link($linktarget, $linktext, $icon);
    echo "<a href=\"$linktarget\">$linktext</a><br>";
} 

/**
 * Prints a select box containing all available layouts.
 * 
 * Requires an active DB-connection.
* @see function print_input_select_categories
 * 
 * @param string $select_name name of the select-inputbox
 * @param int $selected_id id of the layout which should be selected.
 * If set to 0 and $layout_exclude_top == 0, the blank layout is selected.
 * If set to -1, the first available layout is selected.
 * @param int $layout_exclude_id id of a layout to exclude
 * @param int $layout_exclude_top if 0: display "Blank Layout" with ID 0.
 * if 1: don't display "Blank Layout".
 * @return true if successful, false if no layouts are available.
 */
function print_input_select_layout($select_name, $text, $selected_id, $layout_exclude_id, $layout_exclude_top)
{
    $query = "SELECT layout_id,title FROM " . TBL_LAYOUT;
    if ($layout_exclude_id != (-1)) {
        $query .= " WHERE layout_id!='$layout_exclude_id'";
    } 
    $result = sql_query($query);
    if (mysql_num_rows($result) > 0) {
        // Other layouts are available - display them in form of a select-form field
    	print_input_header($text);
        print_input_select_start($select_name);
        if ($layout_exclude_top == 0) {
            print_input_option(0, "-- Blank Layout --", $selected_id);
        }
		while ($row = mysql_fetch_row($result)) {
            if ($selected_id == -1) {
                $selected_id = $row[0];
            } // selected_id == -1 -> select 1. entry
            print_input_option($row[0], $row[1] . " [ID: " . $row[0] . "]", $selected_id);
        } 
        print_input_select_end(0);
        return true;
    } else {
        // No other layout available
        echo "No layout is available.";
        return false;
    } 
} 

/**
 * Show a simple error message.
 * 
 * Prints a whole page from html header to footer and exits the scripts.
 * 
 * @param string $message the message to display on the page.
 * @param string $title the title of the page.
 * @param string $link full URL of the link target.
 * @param string $linkmessage text for the link.
 */
function showmessage($message, $title, $link = "", $linktitle = "&lt; Back to the previous page...")
{
    sql_close();
    html_header("Schlabo's Scripts - $title");
    page_title($title, $message);
    if ($link == 1) {
        echo "<p>Press the Back-button of your browser or <a href=\"javascript: history.back()\">click here</a> to get back to the previous page.</p>";
    } elseif ($link != "") {
        echo "<p><a href=\"$link\">$linktitle</a></p>";
    } 
    html_footer();
    exit;
} 

/**
 * Show a simple error page.
 * 
 * Prints a whole page from html header to footer and exits the scripts.
 * Specialized form of showmessage.
 * 
 * @see function showmessage
 */
function showerror($error_msg, $title = "Error", $link = "", $linktitle = "&lt; Back to the previous page...")
{ 
    // Right now uses showmessage, but could be customized for a more
    // error-like page instead of a general page.
    showmessage ($error_msg, $title, $link, $linktitle);
} 

/**
 * Checks a date in form of "YYYY-MM-DD".
 * 
 * @param string $date date to check, in form of "YYYY-MM-DD".
 * @return bool whether or not it's a valid date.
 */
function check_date($date)
{
    list($year, $month, $day) = explode("-", $date);
    return checkdate($month, $day, $year);
}

/**
* Checks a datetime in form of "YYYY-MM-DD HH:MM:SS"
* 
* @param string $datetime datetime to check, in form of "YYYY-MM-DD HH:MM:SS"
* @return bool whether or not it's a valid datetime.
*/
function check_datetime($datetime)
{
	return (check_date(substr($datetime,0,10)) && (check_time(substr($datetime, 8))));
}

/**
* Checks a time in form of "HH:MM:SS"
* 
* @param string $time time to check, in form of "HH:MM:SS"
* @return bool whether or not it's a valid time.
*/
function check_time($time)
{
	return (ereg("[012][0-9]:[0-5][0-9]:[0-5][0-9]", $time) == 1);
}

/**
 * Checks a path, if it doesn't exist, try to create it.
 * 
 * If script isn't dl and a thumb_dir is defined in the configuration,
 * also check and create the thumbnail path.
 * 
 * @param string $path full server-path to check.
 * Should have a trailing slash, but doesn't have to.
 * @param string $warnings possible warnings are added to this variable.
 * @return string the path with a trailing slash.
 */
function check_path($path, &$warnings)
{
    global $config;
    if (strlen($path) > 0) {
        // check if trailing slash exists
        if ((substr($path, -1) != "\\") && (substr($path, -1) != "/")) {
            $path .= DIRECTORY_SEPARATOR;
        } 
        if (!@is_dir($path)) { // Directory doesn't exist - attempt to create
            create_path($path, "category", $warnings);
        } 
        // Check for thumbnail-dir if picture-script and the thumb-dir is different to normal dir
        if (S_CURRENT != S_DL && $config['thumb_dir'] != "") {
            $create_thumb_path = $path . THUMB_PATH;
            if (!@is_dir($create_thumb_path)) {
                create_path($create_thumb_path, "thumbnail", $warnings);
            } 
        } 
    } 
    return $path;
} 

/**
 * Checks if an URL is valid.
 * 
 * @param string $url URL to check.
 * @param string $warnings possible warnings are added to this variable.
 * @param string $whichurl used for possible warning-message:
 * "The {$whichurl}URL was missing..."
 * @return string the url with a trailing slash.
 */
function check_url($url, &$warnings, $whichurl = "")
{
    if (strlen($url) > 0 && strpos(strtolower($url), "http://") === false && strpos(strtolower($url), "ftp://") === false && strpos(strtolower($url), "ed2k://") === false && strpos(strtolower($url), "sig2dat:///") === false) {
        //$url = "http://" . $url;
        $warnings .= "<strong>Warning:</strong> The {$whichurl}URL ('$url') is missing an http:// or ftp:// at the beginning. Please check the URL if it is correct.<br><br>";
    } 
    // check if trailing slash exists
    if (strlen($url) > 0 && substr($url, -1) != "/") {
        $url .= "/";
    } 
    return $url;
} 

/**
 * Create a path on the server.
 * 
 * @param string $path full server-path to create.
 * @param string $name name of what this path is used for, for info-message 
 * or possible warning-message.
 * @param string $warnings possible warnings are added to this variable.
 */
function create_path($path, $name, &$warnings)
{
    $create_dirs = mkdirs($path, 0775);
    if ($create_dirs == 1) {
        $warnings .= "<strong>Note:</strong> The " . $name . "-path '" . $path . "' was created by the scripts.<br><br>";
    } elseif ($create_dirs == 0) {
        $warnings .= "<strong>Warning:</strong> Unable to create the " . $name . "-path ('" . $path . "') on your server. Please do so yourself and make sure the scripts get access to it (CHMOD it to 775)<br><br>";
    } 
} 

/**
 * Create nested directories
 * 
 * @param string $strPath The full server-path to create
 * @param string $nPermission The CHMODing for the new directories (for example 0775)
 * @return 2: if the directory already exists
 *          1: if directory-creation was successful
 *          0: unable to create directory/ies
 */
function mkdirs($strPath, $nPermission)
{
    $strDirname = substr($strPath, 0, strrpos($strPath, DIRECTORY_SEPARATOR));
    if (@is_dir($strDirname)) {
        return 2;
    } 
    $arMake = array();
    array_unshift($arMake, $strDirname);
    do {
        $bStop = true;
        $nPos = strrpos($strDirname, DIRECTORY_SEPARATOR);
        $strParent = substr($strDirname, 0, $nPos);
        if ((strlen($strDirname) != 0) && (!@is_dir($strParent))) {
            $strDirname = $strParent;
            array_unshift($arMake, $strDirname);
            $bStop = false;
        } 
    } while (!$bStop);
    if (count($arMake) > 0) {
        foreach($arMake as $strDir) {
            if (!@mkdir($strDir, $nPermission)) {
                return 0;
            } 
        } 
    } 
    return 1;
} 

/**
 * Recursivly deletes the specified path, all its contents and subdirectories.
 * 
 * Use with care!
 * 
 * @param string $strPath The full server-path to delete. Has to have a trailing slash / backslash.
 */
function rmdirs($strPath)
{
    if ($dir_handle = @opendir($strPath)) {
        while (($cur_file = readdir($dir_handle)) !== false) {
            if (($cur_file == ".") || ($cur_file == "..")) {
                continue;
            } 
            if (@is_dir($strPath . $cur_file . DIRECTORY_SEPARATOR)) {
                // call self for this directory
                rmdirs($strPath . $cur_file . DIRECTORY_SEPARATOR);
            } else {
                unlink($strPath . DIRECTORY_SEPARATOR . $cur_file); // remove this file
            } 
        } 
        @closedir($dir_handle);
        rmdir($strPath);
    } 
} 

/**
 * Prints the html header for admin-scripts.
 * 
 * Whether the menu is displayed is determined by the global $hidemenu-variable.
 * 
 * @param  $pagetitle the title of the page.
 */
function html_header($pagetitle)
{
    global $config, $headers_printed, $hidemenu, $user, $selflink;
    if ($headers_printed == 2) {
        return;
    } 
    $headers_printed = 2;
    if ($pagetitle != "") {
        $pagetitle = " - " . $pagetitle;
    } 

    ?>
<html>
<head>
<title>Schlabo's Scripts v<?php echo $config['version'] . $pagetitle; ?></title>
<meta http-equiv="Content-Type" content="text/html; charset=iso-8859-1">
<link href="<?php echo $config['images_url']; ?>schlabo.css" rel="stylesheet" type="text/css">
</head>

<body leftmargin="0" topmargin="0" marginwidth="0" marginheight="0">
<table width="100%" border="0" cellpadding="0" cellspacing="0" class="tabledark" background="<?php echo $config['images_url']; ?>layout_logo_bg.jpg">
  <tr>
    <td width="10"><img src="<?php echo $config['images_url']; ?>dot_clear.gif" width="10" height="10"></td>
    <td width="100%"><img src="<?php echo $config['images_url']; ?>dot_clear.gif" width="10" height="10"></td>
  </tr>
  <tr>
    <td width="10"><img src="<?php echo $config['images_url']; ?>dot_clear.gif" width="10" height="1"></td>
    <td width="100%"><img src="<?php echo $config['images_url']; ?>layout_logo.gif" width="298" height="41" alt="Schlabo's Scripts"></td>
  </tr>
</table>
<table width="100%" border="0" cellspacing="0" cellpadding="0">
  <tr class="tabledark">
    <td width="10"><img src="<?php echo $config['images_url']; ?>layout_corner_left.gif" width="10" height="16"></td>
    <td width="150" background="<?php echo $config['images_url']; ?>layout_border_sidebar.gif"><img src="<?php echo $config['images_url']; ?>dot_clear.gif" width="150" height="1"></td>
    <td width="1"><img src="<?php echo $config['images_url']; ?>layout_border_line.gif" width="1" height="16"></td>
    <td width="100%" background="<?php echo $config['images_url']; ?>layout_border_white.gif"><img src="<?php echo $config['images_url']; ?>dot_clear.gif" width="1" height="1"></td>
    <td width="10" align="right"><img src="<?php echo $config['images_url']; ?>layout_corner_right.gif" width="10" height="16"></td>
  </tr>
  <tr height="100%">
    <td width="10" class="tablelight" background="<?php echo $config['images_url']; ?>layout_sidebar_bg_left.gif"><img src="<?php echo $config['images_url']; ?>dot_clear.gif" width="10" height="1"></td>
    <td width="150" valign="top" class="tablelight" background="<?php echo $config['images_url']; ?>layout_sidebar_bg_right.jpg">
<?php
    if ($hidemenu != 1) {
        echo "<span class=\"small\"><strong>User:</strong> " . $user['name'] . "<br>";
        echo "<a href=\"$selflink?action=logout\">Log Out</a><br><br>\n";
        echo "<table width=\"108\" border=\"0\" cellspacing=\"0\" cellpadding=\"0\">";
        echo "<tr><td colspan=\"2\"><span class=\"headline\">Scripts</span></td></tr>";
        navmenu_print_element("Admin", $config['server_url'] . "admin.php?action=showadmin");
        navmenu_print_element("Users", $config['server_url'] . "admin_users.php?action=showadmin");
        navmenu_print_element("Layouts", $config['server_url'] . "admin_layouts.php?action=showadmin");
        if ($config['installed_dl']) {
            navmenu_print_element("DL", $config['server_url'] . "dl_admin.php?action=showadmin");
        } 
        if ($config['installed_ig']) {
            navmenu_print_element("IG", $config['server_url'] . "ig_admin.php?action=showadmin");
        } 
        if ($config['installed_potd']) {
            navmenu_print_element("POTD", $config['server_url'] . "potd_admin.php?action=showadmin");
        } 
        if ($config['installed_sp']) {
            navmenu_print_element("SP", $config['server_url'] . "sp_admin.php?action=showadmin");
        } 
        if ($config['installed_em']) {
            navmenu_print_element("EM", $config['server_url'] . "em_admin.php?action=showadmin");
        } 
        if ($config['installed_gs']) {
            navmenu_print_element("Gamesurf", $config['server_url'] . "gs_admin.php?action=showadmin");
        } 
        echo "<tr><td colspan=\"2\"><br><span class=\"headline\">Help</span></td></tr>";
        navmenu_print_element("Homepage", "http://www.schlabo.com");
        navmenu_print_element("Updates", "http://www.schlabo.com");
        navmenu_print_element("Documentation", "http://www.schlabo.com");
        navmenu_print_element("Support&nbsp;Forum", "http://www.schlabo.com");
        echo "</table><br>";
    } 

    ?>
    <td width="1" bgcolor="#727272"><img src="<?php echo $config['images_url']; ?>dot_clear.gif" width="1" height="1"></td>
    <td width="100%" valign="top"><table width="100%" height="100%" border="0" cellspacing="0" cellpadding="3">
        <tr>
          <td valign="top">
<?php
} 

/**
 * Display the html footer for admin-scripts.
 */
function html_footer()
{
    global $selflink, $hidemenu, $config;
    echo "<p>&nbsp;</p>";
    if ($hidemenu == 0) {
        echo "<p align=\"right\"><a href=\"$selflink?action=logout\">Logout</a></p>";
    } 

    ?>
		</td>
        </tr>
      </table>
	</td>
    <td width="10">&nbsp;</td>
  </tr>
</table>
<table width="100%" border="0" cellspacing="0" cellpadding="0">
  <tr bgcolor="#727272"> 
    <td colspan="2"><img src="/images/layout/dot_clear.gif" width="1" height="1"></td>
  </tr>
  <tr> 
    <td width="10"><img src="/images/layout/dot_clear.gif" width="10" height="1"></td>
    <td width="100%" class="small">Schlabo's Scripts <?php echo $config['version']; ?><br> <a href="http://www.schlabo.com/general/copyright.shtml" target="_blank">Copyright 
      &copy; 1999-2004</a></td>
  </tr>
</table>
</body>
</html>

<?php
} 

?>