# Creates the procedure fill_ring(), which inserts 70000 rows into t1 (id INT
# PRIMARY KEY, c INT). With innodb_limit_optimistic_insert_debug = 2 and
# 4 KiB pages, the rows take more pages than the 32 page tracking blocks hold
# page IDs. With innodb_max_dirty_pages_pct = 0 the page cleaner writes each
# of them.

DELIMITER |;
CREATE PROCEDURE fill_ring()
BEGIN
  SET SESSION cte_max_recursion_depth = 70000;
  INSERT INTO t1
    WITH RECURSIVE seq (n) AS
      (SELECT 1 UNION ALL SELECT n + 1 FROM seq WHERE n < 70000)
    SELECT n, n FROM seq;
END|
DELIMITER ;|
