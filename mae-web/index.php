<?php

require("common_autoconfig.php");
require("common_admin.php");
$selflink = "index.php";

sql_connect();
if (!isset($_REQUEST['action']) || $_REQUEST['action'] == "main")
{
	main();
}
elseif ($_REQUEST['action'] == "add_text_form")
{
	add_text_form();
}
elseif ($_REQUEST['action'] == "add_text")
{
	add_text();
}
elseif ($_REQUEST['action'] == "edit")
{
	edit();
}
elseif ($_REQUEST['action'] == "export")
{
	export();
}
elseif ($_REQUEST['action'] == "stats")
{
	stats();
}
elseif ($_REQUEST['action'] == "searchreplace")
{
	searchreplace();
}
sql_close();
basic_html_footer();
exit;

function main()
{
	global $selflink;
	basic_html_header("Main");
	
	echo "<form action=\"".$selflink."?action=add_text_form\" method=\"post\">";
	print_input_submit("Add Text");
	echo "</form>";
	echo "<form action=\"".$selflink."?action=edit\" method=\"post\">";
	print_input_submit("Edit / Translate");
	echo "</form>";
	echo "<form action=\"".$selflink."?action=export\" method=\"post\">";
	print_input_submit("Export");
	echo "</form>";
	echo "<form action=\"".$selflink."?action=stats\" method=\"post\">";
	print_input_submit("Statistics");
	echo "</form>";
	echo "<form action=\"".$selflink."?action=searchreplace\" method=\"post\">";
	print_input_submit("Search and Replace");
	echo "</form>";
	
	$query = "SELECT * FROM ".TBL_GT_ENG." ORDER BY obj_type,obj_id,state";
	$result = sql_query($query);
	
    echo "<table border=1 cellspacing=0 cellpadding=3 width=\"100%\">";
    echo "<tr><td><strong>ID</strong></td><td><strong>Obj.&nbsp;ID</strong></td><td><strong>Obj.&nbsp;Type</strong></td><td><strong>Text&nbsp;Type</strong></td><td><strong>State</strong></td><td><strong>Target</strong></td><td width=\"100%\"><strong>Text</strong></td></tr>";
    $prev_obj_id = -1;
    $light_dark = true;
    while ($row = mysql_fetch_row ($result)) {
            $count = 0;
            $tdstring = "";
            foreach ( $row as $val ) {
                    $count++;
                    if ($count == 2)
                    {
                    	if ($val != $prev_obj_id)
                    	{
                    		$light_dark = !$light_dark;
                    	}
                    	$prev_obj_id = $val;
                    }
                    $tdstring .= "<td>$val</td>";
            }
            echo "<tr class=\"";
            echo ($light_dark) ? "trlight" : "trdark";
            echo "\">";
            echo $tdstring;
            echo "</tr>";
    }
    echo "</table>";
}

function searchreplace()
{
	global $selflink;
	basic_html_header("Search and Replace");
	echo "<p><a href=\"".$selflink."?action=main\">Return to main view...</a></p>\n";
	
	echo "Currently inactive - first define terms directly in the source code.";
	return;
	
	// Read whole text data into array
	$query = "SELECT text_id,text FROM ".TBL_GT_GER;
	$result = sql_query($query);
	$gametext = array();
    while ($row = mysql_fetch_assoc ($result))
    {
    	$gametext[$row['text_id']] = $row['text'];
    }
    
    // Do search and replace
    $replacewith = array("ä", "ö", "ü", "Ä", "Ö", "Ü", "ß");
    $searchfor = array("-ae-", "-oe-", "-ue-", "-AE-", "-OE-", "-UE-", "-ss-");
    foreach ($gametext as $curid => $curtext)
    {
    	$gametext[$curid] = str_replace($searchfor, $replacewith, $curtext);
    	// Update database
    	$query = "UPDATE ".TBL_GT_GER." SET text='".addslashes($gametext[$curid])."' WHERE text_id=".$curid;
    	$result = sql_query($query);
    }
    
    
}

function edit()
{
	global $selflink;
	
	$num_per_page = 10;
	
	basic_html_header("Edit / Translate");
	echo "<p><a href=\"".$selflink."?action=main\">Return to main view...</a></p>\n";
	
	$editdata = request_variable_check_setdefault("editdata", true, 0);
	$startat = request_variable_check_setdefault("startat", true, 0);
	$fromdb = request_variable_check_setdefault("db_from", false, TBL_GT_ENG);
	$todb = request_variable_check_setdefault("db_to", false, TBL_GT_GER);
	
	if ($editdata)
	{
		for ($count = 0; $count < $num_per_page; $count ++)
		{
			if (isset($_POST['text_new'][$count]) && $_POST['text_new'][$count] != "")
			{
				// This text is to be edited / translated
				if ($fromdb == $todb)
				{
					// Edit (Update)
					if ($_POST['text_new'][$count] != $_POST['text_old'][$count])
					{
						// Text was changed.
						$query = "UPDATE ".$todb." SET text='".addslashes($_POST['text_new'][$count])."' WHERE text_id=".$_POST['text_id'][$count];
						$result = sql_query($query);
					}
				} else {
					// Translate (Insert)
					$query = "INSERT INTO ".$todb." (obj_id, obj_type, text_type, state, target_obj_id, text) VALUES (";
					$query .= "'".$_POST['obj_id'][$count]."',";
					$query .= "'".$_POST['obj_type'][$count]."',";
					$query .= "'".$_POST['text_type'][$count]."',";
					$query .= "'".$_POST['state'][$count]."',";
					$query .= "'".$_POST['target_obj_id'][$count]."',";
					$query .= "'".addslashes($_POST['text_new'][$count])."'";
					$query .= ")";
					$result = sql_query($query);
				}
			}
		}
		
		$startat += $num_per_page;	
	}
	
	// Print form to change page
	echo "<form action=\"$selflink?action=edit\" method=\"post\">";
	print_input_hidden("editdata", 0);
	echo "<table border=0><tr><td>";
	print_input_text("startat", "Display from...", $startat, 4, 6);
	echo "</td><td>";
	
	print_input_select_start("db_from", "From DB");
	print_input_option(TBL_GT_ENG, "English", $fromdb);
	print_input_option(TBL_GT_GER, "German", $fromdb);
	print_input_select_end();
	echo "</td><td>";
	
	print_input_select_start("db_to", "To DB");
	print_input_option(TBL_GT_ENG, "English", $todb);
	print_input_option(TBL_GT_GER, "German", $todb);
	print_input_select_end();
	echo "</td></tr><tr><td colspan=3>";
	print_input_submit("Change");
	echo "</td></tr></table>";
	echo "</form>";
	
	// Print 20 text fields
	echo "<form action=\"$selflink?action=edit\" method=\"post\">";
	print_input_hidden("editdata", 1);
	print_input_hidden("startat", $startat);
	print_input_hidden("db_from", $fromdb);
	print_input_hidden("db_to", $todb);
	
	$query = "SELECT text_id,obj_id,obj_type,text_type,state,target_obj_id,text FROM ".$fromdb." ORDER BY text_id LIMIT ".$startat.", ".$num_per_page;
	$result = sql_query($query);
	
    while ($row = mysql_fetch_assoc ($result))
    {
    	echo "Text ID: ".$row['text_id']."<br><ul>";
    	//print_input_hidden
    	print_input_hidden("text_id[]", $row['text_id']);
    	print_input_hidden("obj_id[]", $row['obj_id']);
    	print_input_hidden("obj_type[]", $row['obj_type']);
    	print_input_hidden("text_type[]", $row['text_type']);
    	print_input_hidden("state[]", $row['state']);
    	print_input_hidden("target_obj_id[]", $row['target_obj_id']);
    	if ($fromdb == $todb)
    	{
    		// Edit
    		print_input_hidden("text_old[]", $row['text']);
    	} else {
    		// Translate
			print_input_textarea("text_old[]", "Original Text", $row['text'], 70, 4, 1024);
    	}
		print_input_textarea("text_new[]", "New Text", ($fromdb == $todb) ? $row['text'] : "", 70, 4, 1024);
		echo "</ul>";
	}
	
	print_input_submit("Edit / Translate");
	echo "</form>";
	
}

function export()
{
	global $selflink;
	basic_html_header("Export");
	
	echo "<p><a href=\"".$selflink."?action=main\">Return to main view...</a></p>\n";
	
	print_warning("Don't forget to distribute the generated files!");
	echo "<p>&nbsp;</p>";
	
	do_export("eng");
	do_export("ger");
	
    echo "<p>&nbsp;</p>";
    print_ok("Exporting finished");
}

function do_export($language)
{
	// Create two text files. One containing defines, which are compatible with the old R_...
	// The other one should contain insert statements for the database.
	
	$src_table = ($language == "eng") ? TBL_GT_ENG : TBL_GT_GER;
	
	$query = "SELECT obj_id,obj_type,text_type,state,target_obj_id,text FROM ".$src_table." ORDER BY obj_id,obj_type,state,text_type,target_obj_id";
	$result = sql_query($query);
	$table_name = "j2_gt";
	
	
    $file_sql = @fopen("j2gt_".$language.".sql", 'w');
    $file_mae = @fopen("j2gt_".$language.".mae", 'w');
    $file_define = @fopen("GameTextDefines_".$language.".h", 'w');
    if (!fwrite ($file_sql, "CREATE TABLE ".$table_name." (text_id INTEGER NOT NULL, text LONG VARCHAR)\n")) {
        showerror("Unable to write to file " . $config['server_path'] . $config_file . ".<br>Please check if the script has permission to write in this directory (should be CHMODed to 775 or 755)", "Can not write to file", "$selflink?action=main", "&lt; Back to the general admin...");
    } 
    fwrite ($file_sql, "CREATE UNIQUE INDEX text_id_idx ON j2_gt (text_id)\n");
    // Write data
    $index = 0;
    while ($row = mysql_fetch_assoc ($result))
    {
    	$index++;
    	
    	// SQL query can't be inserted easily into the database, because text is a long
    	// text and here the SQL command doesn't work in symbian. Therefore it has to be done in a C++ way instead of SQL,
    	// so we'll prepare the data in a format which is easier to parse.
    	//$sql_query = "INSERT INTO ".$table_name." (text_id, text) VALUES (".$index.",'".$row['text']."')\n";
    	
    	//$mae = $index."|";
    	$mae = $row['text']."|";
    	
    	// Add object type (uppercase!)
    	$name = "R_".strtoupper($row['obj_type'])."_";
    	
    	// Convert 'look' to 'desc'
    	if ($row['obj_type'] == "room" && $row['text_type'] == "look")
    		$row['text_type'] = "desc";
    		
    	// Add text type only for rooms, objects and inventory
    	if ($row['obj_type'] == "room" || $row['obj_type'] == "obj" || $row['obj_type'] == "inv")
    		$name .= strtoupper($row['text_type']) . "_";
    		
    	// Format object ids to be at least 2 chars long
    	$name .= sprintf("%02d",$row['obj_id']);
    	
    	// Inventory use with - add target id
	    if ($row['text_type'] == "usewith")
	    	$name .= "_".sprintf("%02d",$row['target_obj_id']);
	    
	    // Add state
	    if ($row['obj_type'] != "reg" && $row['obj_type'] != "misc")
	    	$name .= "_".sprintf("%02d",$row['state']);
    	
    	// Create define to stay compatible to the previous format and make everything more readable.
    	$define = "#define ".$name." ";
    	// Format the file to look cooler.
    	$length = strlen($define);
    	if ($length < 50)
    	{
    		for ($i = 0; $i < (50-$length); $i++)
    		{
    			$define .= " ";
    		}
    	}
    	$define .= $index."\n";
    	
    	// Print and write to file.
    	print "<strong>".$name."</strong>: ".$mae."<br>\n";
    	//fwrite ($file_sql, $sql_query);
    	fwrite ($file_mae, $mae);
    	fwrite ($file_define, $define);
    	
    }
    
    fclose($file_sql);
    fclose($file_mae);
    fclose($file_define);
    
}

function add_text()
{
	global $selflink;
	basic_html_header("Add Text");
	
	for ($count = 0; $count < 5; $count ++)
	{
		if (isset($_POST['obj_id'][$count]) && $_POST['obj_id'][$count] > 0)
		{
			$query = "INSERT INTO ".$_POST['db_to']." (obj_id, obj_type, text_type, state, target_obj_id, text) VALUES (";
			$query .= "'".$_POST['obj_id'][$count]."',";
			$query .= "'".$_POST['obj_type'][$count]."',";
			$query .= "'".$_POST['text_type'][$count]."',";
			$query .= "'".$_POST['state'][$count]."',";
			$query .= "'".$_POST['target_obj_id'][$count]."',";
			$query .= "'".addslashes($_POST['text'][$count])."'";
			$query .= ")";
			
			$result = sql_query($query);
		}
	}
	
	main();
	
}

function add_text_form()
{
	global $selflink;
	basic_html_header("Add Text Form");
	
	echo "<form action=\"?action=add_text\" method=\"post\">";
	
	print_input_select_start("db_to", "Add to DB");
	print_input_option(TBL_GT_ENG, "English", TBL_GT_ENG);
	print_input_option(TBL_GT_GER, "German", TBL_GT_ENG);
	print_input_select_end();
	
	echo "<table border=1 cellspacing=0>";
	for ($i = 0; $i < 5; $i++)
	{
		echo "<tr>";
		echo "<td valign=\"top\">";
		print_input_text("obj_id[]", "Obj.&nbsp;ID", "", 4, 6);
		echo "</td><td valign=\"top\">";
		print_input_select_start("obj_type[]", "Obj.&nbsp;Type");
		print_input_option("obj", "Object", "obj");
		print_input_option("room", "Room", "obj");
		print_input_option("cut", "Cutscene", "obj");
		print_input_option("inv", "Inventory", "obj");
		print_input_option("reg", "Registration", "obj");
		print_input_option("misc", "Miscellaneous", "obj");
		print_input_select_end();
		echo "</td><td valign=\"top\">";
		print_input_select_start("text_type[]", "Text&nbsp;Type");
		print_input_option("name", "Name", "look");
		print_input_option("look", "Look", "look");
		print_input_option("use", "Use", "look");
		print_input_option("take", "Take", "look");
		print_input_option("talk", "Talk", "look");
		print_input_option("usefail", "Use Fail", "look");
		print_input_option("usewith", "Use With", "look");
		print_input_option("nousewith", "Use With Fail", "look");
		print_input_option("enter", "Enter", "look");
		print_input_select_end();
		echo "</td><td valign=\"top\">";
		print_input_text("state[]", "State", "0", 4, 6);
		echo "</td><td valign=\"top\">";
		print_input_text("target_obj_id[]", "Target&nbsp;Obj.&nbsp;ID", "0", 4, 6);
		echo "</td><td valign=\"top\">";
		print_input_textarea("text[]", "Text", "", 70, 4, 1024);
		echo "</td></tr>";
	}
	echo "</table>";
	print_input_submit_cancel("Add", $selflink, "main");
}

function stats()
{
	global $selflink;
	basic_html_header("Statistics");
	echo "<p><a href=\"".$selflink."?action=main\">Return to main view...</a></p>\n";
		
	print_subheadline("English");
	do_stats("eng");
	echo "<p>&nbsp;</p><hr>";
	print_subheadline("German");
	do_stats("ger");
    
}

function do_stats($language)
{
	$src_table = ($language == "eng") ? TBL_GT_ENG : TBL_GT_GER;
	
	$query = "SELECT text FROM ".$src_table;
	$result = sql_query($query);
	
	echo "Number of entries: ".mysql_num_rows($result)."<br><br>\n";
    while ($row = mysql_fetch_assoc ($result))
    {
    	echo $row['text']."<br>\n";
    }
}
?>
