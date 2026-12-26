<?php

/**
 * The database configuration file.
 * 
 * @version $Id: config_db.php,v 1.6 2004/09/13 09:29:14 schlabo Exp $
 * @author Andreas Jakl 
 * @copyright Andreas Jakl 2003
 * @package schlabo_config
 */
 
// Database-settings
$config['db_host'] = 'localhost';
$config['db_database'] = 'mae';
$config['db_user'] = 'root';
$config['db_pwd'] = '';
$config['db_persistency'] = '0';
$config['debug'] = 1;

define('TBL_GT_ENG',"gametext_eng");
define('TBL_GT_GER',"gametext_ger");

// Functions to access a mysql-database
function sql_connect() {
	
        global $db, $db_connection, $config;
        if ($db) {
                showerror("A link to the database has already been established");
        }
        if ($config['db_persistency'] == '0') {
                $db = @mysql_connect($config['db_host'],$config['db_user'],$config['db_pwd']);
        } else {
                $db = @mysql_pconnect($config['db_host'],$config['db_user'],$config['db_pwd']);
        }
        if ($db) {
                if ($config['db_database'] != "") {
                        $select_db = mysql_select_db($config['db_database'],$db);
                        if ($select_db) {
                                $db_connection = 1;
                                return true;
                        } else {
                                @mysql_close($db);
                        }
                }
        }
        $msg = "Could not connect to the database.<br>".mysql_errno() . ": " . mysql_error();
        showerror($msg);
}

function sql_close() {
        global $db, $result, $db_connection;
        if (isset($db) && $db_connection == 1) {
                if (isset($result)) {
                        @mysql_free_result($result);
                        unset($result);
                }
                $return = mysql_close($db);
                unset($db);
                $db_connection = 0;
                return $return;
        }
        return false;
}

function sql_query($query) {
        global $config;
        if ($config['debug'] > 0) { echo "<b>SQL:</b> $query<br>"; }
        if ($config['debug'] == 2) {
                if ((substr($query,0,6) == "UPDATE") || (substr($query,0,6) == "CREATE") || (substr($query,0,6) == "INSERT") || (substr($query,0,6) == "DELETE")) {
                        return;
                }
        }
        $query_db = mysql_query($query);
        if ($query_db) {
                return $query_db;
        } else {
                $msg = "There has been an error with this SQL-Query: ".$query."<br>".mysql_errno() . ": " . mysql_error();
                showerror($msg);
        }
}

function debug_print_results($result) {
        echo "<table border=1 cellspacing=0 cellpadding=3>";
        while ($row = mysql_fetch_row ($result)) {
                echo "<tr>";
                $count = 0;
                foreach ( $row as $val ) {
                        $count++;
                        echo "<td><b>$count:</b> $val\n</td>";
                }
                echo "</tr>";
        }
        echo "</table>";
}

/**
 * Helper-function to make more readable code when compiling update-queries to the database.
 * Adds xx='yy' to the query. Note: Does not add anything if the key is not set in the source array.
 *
 * @param string &$query the query-string to add the new part to.
 * @param bool $comma_at_end specifies whether to add a comma at the end of this part of the query.
 * @param bool $addslashes specifies whether to use the PHP-addslashes function for the value.
 * @param array $source_array the array to take the value from
 * @param string $array_key key of the array, the corresponding value will be added to the statement.
 * @param string $sql_key optional. Only specify if different to the array key. If specified, it tells
 * the name of the key in the sql-statement.  
 */
function add_to_update_query(&$query, $comma_at_end, $addslashes, $source_array, $array_key, $sql_key = "")
{
	if (!isset($source_array[$array_key])) { return; }
	if ($sql_key == "") {
		$sql_key = $array_key;
	}
	$query .= $sql_key."='";
	if ($addslashes) {
		$query .= addslashes($source_array[$array_key]);
	} else {
		$query .= $source_array[$array_key];
	}
	$query .= "'";
	if ($comma_at_end) {
		$query .= ",";
	}
}

?>