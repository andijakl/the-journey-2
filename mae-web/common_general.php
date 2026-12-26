<?php

/**
 * Common routines used by both admin-scripts and public scripts
 * 
 * @version $Id: common_general.php,v 1.5 2004/03/24 21:24:30 schlabo Exp $
 * @author Andreas Jakl 
 * @copyright Andreas Jakl 2003
 * @package schlabo_general
 */
// If magic quotes GPC is activated in PHP.ini, remove them.
// They should be deactivated if possible in the PHP-config for maximum performance.
set_magic_quotes_runtime(0); // Disable Magic Quotes Runtime
if (get_magic_quotes_gpc()) {
    remove_magic_quotes($_GET);
    remove_magic_quotes($_POST);
    remove_magic_quotes($_REQUEST);
    remove_magic_quotes($_COOKIE);
} 


/**
 * Tries to get the visitor-IP.
 * 
 * @return string visitor-IP.
 */
function get_visitor_ip()
{
    if (isset($_SERVER["HTTP_X_FORWARDED_FOR"])) {
        $ip = $_SERVER["HTTP_X_FORWARDED_FOR"];
    } elseif (isset($_SERVER["HTTP_CLIENT_IP"])) {
        $ip = $_SERVER["HTTP_CLIENT_IP"];
    } else {
        $ip = $_SERVER["REMOTE_ADDR"];
    } 
	if (strstr($ip, ', ')) {
    	$ips = explode(', ', $remoteIP);
    	$ip = $ips[0];
	}
	return $ip;
}

/**
 * Sends an email.
 * 
 * Requires email-address to be set in general configuration.
 * 
 * @param string $to recipient of the email.
 * @param string $subject subject of the email.
 * @param string $message text of the email.
 * @param string $headers additional headers. The function does already 
 * add all necessary ones.
 */
function sendmail($to, $subject, $message, $headers)
{
    global $config;
    if ($config['email_address'] == "") {
        return false;
    } 
    ini_set('sendmail_from', $config['email_address']);
    $headers .= "MIME-Version: 1.0\r\n";
    $headers .= "Content-type: text/plain; charset=iso-8859-1\r\n";
    $headers .= "Content-Transfer-Encoding: 8bit\r\n";
    $headers .= "From: <" . $config['email_address'] . ">\r\n";
    $headers .= "To: <" . $to . ">\r\n";
    $headers .= "Reply-To: <" . $config['email_address'] . ">\r\n";
    $headers .= "Return-Path: <" . $config['email_address'] . ">\n";
    $headers .= "X-Priority: 3\r\n";
    $headers .= "X-Mailer: Schlabo's Scripts " . $config['version'];
    mail("", $subject, $message, $headers);
    return true;
} 

/**
 * Remove magic quote from superglobal variables.
 * 
 * @param array $x superglobal array from which to remove quotes ($_GET, $_POST, $_COOKIE)
 */
function remove_magic_quotes(&$x)
{
    if (is_array($x)) {
        while (list($key, $value) = each($x)) {
            if ($value) remove_magic_quotes($x[$key]);
        } 
    } else if (ini_get('magic_quotes_sybase')) {
        $x = preg_replace("/''/", "'", $x);
    } else if (get_magic_quotes_gpc()) {
        $x = stripslashes($x);
    } /*else if (get_magic_quotes_runtime()) {
        $x = preg_replace("/\\\"/", '"', $x);
    } */
} 



/**
 * Checks if the specified variable is set and not empty in the $_REQUEST-array, otherwise
 * redirect to an error-page or return false.
 *
 * @param string $request_variable variable set in $_REQUEST-array.
 * @param string $error_msg message to display if variable is not set.
 * If set to false, this function will return false instead of displaying an error-msg.
 * @return mixed content of the request-variable if set. If error, either doesn't return
 * (if displaying error-message) or returns flase if the variable is not set.
 */
function request_variable_check($request_variable, $error_msg)
{
    if (isset($_REQUEST[$request_variable]) && $_REQUEST[$request_variable] != "") {
        return $_REQUEST[$request_variable];
    } else {
		if ($error_msg == false) {
		    return false;
		} else {		
        	showerror($error_msg);
		}
    }
}

/**
 * Checks if the specified variable is set in the $_REQUEST-array. If yes, return its value,
 * otherwise return the default value. Optionally this function can also check if it's numeric.
 * 
 * @param string $request_variable variable set in $_REQUEST-array.
 * @param bool $isnumeric if true, checks the request-variable if its numeric, otherwise the type
 * won't be checked.
 * @param mixed $default default value to return if it's not set or (optionally) not numeric.
 */
function request_variable_check_setdefault($request_variable, $isnumeric, $default)
{
	if (isset($_REQUEST[$request_variable])) {
		if ( (!$isnumeric) || ($isnumeric && is_numeric($_REQUEST[$request_variable]))) {
		    return $_REQUEST[$request_variable];
		}
	}
	return $default;
}

/**
 * Retrieves all information about this entry and return it as associative array
 * 
 * @param int $entry_id id of the entry to retrieve all information for.
 * @return array associative array containing all available information about this entry.
 */
function get_all_entry_info($entry_id)
{ 
    // Stuff from entry-db
    $query = "SELECT entry.entry_id,title,filename,url,path,external,entry_type,download_type,filesize,views,dateadded,datemodified,rating,comments,users_id,access_id,visible"; 
    // stuff from entry_plus-db + tbl_cat_entries
    $query .= ",mirrors,screenshots,ratings,description,custom,author,author_contact,copyright,pos";
    $query .= " FROM " . TBL_CAT_ENTRIES . " AS catents," . TBL_ENTRY . " AS entry," . TBL_ENTRY_PLUS . " AS eplus WHERE entry.entry_id='$entry_id' AND catents.entry_id=entry.entry_id AND eplus.entry_id=entry.entry_id";
    $result = sql_query($query);
    return mysql_fetch_assoc($result);
} 

/**
 * Returns mirrors and their views as an associative array.
 * 
 * If only the total views of the mirrors are needed, use instead:
 * 
 * @see get_entry_mirror_views()
 * @param int $entry_id id of the entry to retrieve mirror-information for.
 * @param bool $get_mirror_views set whether to add an additional key to the returned
 * array containing the total views of the mirrors (mirror_views)
 * @param bool $order_by_views true: order mirrors by views, false: custom order
 * @return array associative array containing all information about the mirrors 
 * for this entry ("entry_mirrors_id", "mirror_url", "views").
 * Plus an extra entry "mirror_views" containing total views of all mirrors.
 * (does not contain the views of the entry itself!)
 */
function get_entry_mirrors($entry_id, $get_mirror_views, $order_by_views)
{
    $query = "SELECT entry_mirrors_id,mirror_url,views,mirror_title FROM " . TBL_ENTRY_MIRRORS . " WHERE entry_id='$entry_id'";
    if ($order_by_views) { $query .= " ORDER BY views"; }
    $result = sql_query($query);
    $mirrors_info = array();
    $mirror_views = 0;
    while ($row = mysql_fetch_assoc($result)) {
        array_push($mirrors_info, $row);
        $mirror_views += $row["views"];
    } 
	if ($get_mirror_views) {
		$mirrors_info["mirror_views"] = $mirror_views;
	}
    return $mirrors_info;
} 

/**
 * Converts a filesize specified in bytes to a human readable representation as
 * a string.
 *
 * @param int $number number of bytes
 * @return string string with rounded, human-readable filesize.
 */
function human_readable_filesize($number)
{
 	$suffixes=array(" B", " KB", " MB", " GB", " TB", " PB", " EB");
	$usesuf = 0;
	$n = (float) $number; //Appears to be necessary to avoid rounding
	while( $n >= 1024 ) {
		$n /= (float) 1024;
		$usesuf++;
	}
	$places = 2 - floor( log10( $n ) );
	$places = max( $places, 0 );
	$retval = number_format( $n, $places, ".", "" ) . $suffixes[$usesuf];
	return $retval;
}

/**
* Parses a path and returns an associative array containing information
* about the parts of the path. Works like the pathinfo()-function of php, only
* more accurate and adds a new key called 'filename'.
* 
* @param string $path server-path to parse
* @return array an associative array containing information about the path.
*/
function get_pathinfo($path) {
	// Get which path seperator to use - unix or nt-path
	$separator = strpos($path, "/") > -1 ? "/" : "\\";
	// Split up path to get individual parts
	$parts = explode($separator, $path);
	$file = $parts[sizeof($parts)-1];
	// Call PHP-function to get information
	$path_info = pathinfo($file);
	
	if ($path_info['dirname'] == ".") {
		$path_info['dirname'] = "";
	}
	
	$dir = implode($sep, array_slice($parts, 0, -1));
	//(!$dir && $file) && $dir = ".";
	
	if (isset($path_info['extension'])) {
		$extension_length = strlen($path_info["extension"]);
	}
	
	// Get basename of file without extension
	if(isset($extension_length) && $extension_length) {
		$path_info["basename"] = substr($file, 0, - ($extension_length+1));
	} else {
		$file && $path_info["basename"] = $file;
	}

	$path_info["basename"];
	$dir && $path_info["dirname"] = $dir ? $dir : ".";
	$path_info['filename'] = $path_info['basename'];
	
	// Create filename array key
	if (isset($pi['extension'])) {
		$path_info['filename'].= ".".$path_info['extension'];
	}
	return $path_info;
}


/**
 * Formats a date-array in a way that's compatible to mysql.
 * Such a date-array is returned by the PHP-function getdate().
 * 
 * @param array $datearray associative array containing date and time-information in
 * the keys 'year', 'mon', 'mday', 'hours', 'minutes', 'seconds'.
 * @return string formatted date-string in the form 'YYYY-MM-DD HH:MM:SS'
 */
function create_sqldate($datearray)
{
    return $datearray['year'] . '-' . $datearray['mon'] . '-' . $datearray['mday'] . ' ' . $datearray['hours'] . ':' . $datearray['minutes'] . ':' . $datearray['seconds'];
} 


/**
 * Creates links to the thumbnail and the picture according to the config.
 * The links are written as thumb_link and pic_link into the array specified
 * as the first parameter.
 *
 * @param array $entry_info both 'pic_link' and 'thumb_link' are added to this array.
 * It also has to contain the keys 'url' and 'filename'
 * @param int $entry_id id of the screenshot
 * @param bool $slideshow add additonal information to pic_link (if we are not in dd-mode) so
 * that a slideshow can be enabled
 * @param string $override_download_type if not set to 'xx', use this download type
 * instead of the default download type specified in the config.
 * @param int $layout_id id of the layout to use for the link
 * @param bool $use_category use global vars $category, $cat_sortby and $cat_startat to
 * append these infos to the link.
 */
function create_imglink(&$entry_info, $entry_id, $slideshow, $override_download_type, $layout_id, $use_category)
{
	global $config;
	
    $cur_file_ext = array_pop(explode('.', $entry_info["filename"]));
    $cur_file_name = basename($entry_info["filename"], '.' . $cur_file_ext);
	
	// Link to the picture through the showpic-script
	$entry_info["pic_link"] = $config['server_url'] . "sp.php?entry_id=" . $entry_id . "&layout_id=" . $layout_id;
	if ($slideshow && $use_category) {
		global $category, $cat_sortby, $cat_startat;
		$entry_info["pic_link"] .= "&category_id=" . $category["category_id"] . "&cat_sortby=" . $cat_sortby . "&cat_startat=" . $cat_startat . "&slideshow=1"; 
	}
	
	if ($override_download_type == "dd" || ($override_download_type == "xx" && $config['download_type_im'] == "dd")) {
    	// Real full URL of the picture
   		//$entry_info["pic_link"] = $entry_info["url"] . $entry_info["filename"];
	    // Real full URL of the thumbnail
	    $entry_info["thumb_link"] = ($entry_info["url"]) . $config['thumb_dir'] . $config['thumb_prefix'] . $cur_file_name . $config['thumb_suffix'] . "." . $cur_file_ext; 
	} else {
	    // Link to the thumbnail through the showpic-script
	    $entry_info["thumb_link"] = $config['server_url'] . "sp_showpic.php?entry_id=" . $entry_id . "&thumb=1";
	}
}

/**
 * Returns a link to the file according to the config.
 *
 * @param int $entry_id id of the entry to create the link for.
 * @param int $mirror_id if set to 0, don't add mirror_id to query, otherwise
 * use the mirror_id specified here for the URL
 * @param string $urlfilename full URL+filename to the file
 * @param string $override_download_type if not set to 'xx', use this download type
 * instead of the default download type specified in the config.
 * @param int $layout_id id of the layout to use for the link
 * @param bool $use_category use global vars $category, $cat_sortby and $cat_startat to
 * append these infos to the link.
 * @return string link to the file according to the config
 */
function create_filelink($entry_id, $mirror_id, $urlfilename, $override_download_type, $layout_id, $use_category)
{
	global $config, $category, $cat_sortby, $cat_startat;
	
	if ($mirror_id == 0) {
		// We're working on the main download-URL here
		$mirror_link = "";
		$download_type = $config['download_type'];
	} else {
		// URL we have to create is for a mirror
		$mirror_link = "&mirror_id=".$mirror_id;
		$download_type = $config['download_type_mirrors'];
	}
	
	// Non-default download type specified for this file
	if ($override_download_type != 'xx') {
		$download_type = $override_download_type;
	}
	
	// Link to the file according to the config
	if ($config['download_5secs']) {
		// Link to the 5 secs-page
	    $filelink = $config['server_url'] . "dl_startdl.php?entry_id=".$entry_id."&layout_id=".$layout_id . $mirror_link;
		if ($use_category) {
			global $category, $cat_sortby, $cat_startat;
		    $filelink .= "&category_id=" . $category["category_id"] . "&cat_sortby=" . $cat_sortby . "&cat_startat=" . $cat_startat;
		}
		return $filelink;
	} else {
		// Otherwise, we have to differentiate between direct download and the other modes
		if ($download_type == "dd") {
			// Direct download - link to the file
			return $urlfilename;
		} else {
			// Hidden Redirect / Secure Stream: Link to the file using the scripts
			return $config['server_url'] . "dl_streamfile.php?entry_id=".$entry_id."&layout_id=".$layout_id.$mirror_link;
		}
	}
}


/**
 * Checks if an email address is valid or not.
 * 
 * @return true if valid, false if invalid.
 */
function emailvalidate($email_address) {
	return preg_match("/^[_a-zA-Z0-9-](\.{0,1}[_a-zA-Z0-9-])*@([a-zA-Z0-9-]{2,}\.){0,}[a-zA-Z0-9-]{2,}(\.[a-zA-Z]{2,4}){1,2}$/", $email_address);
}

?>