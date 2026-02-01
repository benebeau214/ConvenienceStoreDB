#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

void displayMenu();
int getUserChoice();
void Query1();
void Query2();
void Query3();
void Query4();
void Query5();
void Query6();
void Query7();
void exitProgram();

MYSQL *conn;

int main() {

    MYSQL_RES *res;
    MYSQL_ROW row;

    const char *server = "localhost";
    const char *user = "root";
    const char *password = "1234"; 
    const char *database = "store"; 

    // MySQL 초기화
    conn = mysql_init(NULL);
    if (conn == NULL) {
        fprintf(stderr, "mysql_init() failed\n");
        return 1;
    }

    // SSL 모드 설정 (비활성화)
    // 리눅스, 맥에서는 필요 없음
    unsigned int ssl_mode = SSL_MODE_DISABLED;
    mysql_options(conn, MYSQL_OPT_SSL_MODE, &ssl_mode);

    // MySQL 서버 연결
    if (mysql_real_connect(conn, server, user, password, database, 3306, NULL, 0) == NULL) {
        fprintf(stderr, "mysql_real_connect() failed. Error: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }


    while(1){
        displayMenu();
        int choice = getUserChoice();
        switch(choice){
            case 1: Query1(); break;
            case 2: Query2(); break;
            case 3: Query3(); break;
            case 4: Query4(); break;
            case 5: Query5(); break;
            case 6: Query6(); break;
            case 7: Query7(); break;
            case 0: exitProgram(); break;
        }
    }

    mysql_close(conn);

    return 0;
}

void displayMenu(){
    printf("----------- SELECT QUERY TYPES ------------\n");
    printf("1. TYPE 1\n");
    printf("2. TYPE 2\n");
    printf("3. TYPE 3\n");
    printf("4. TYPE 4\n");
    printf("5. TYPE 5\n");
    printf("6. TYPE 6\n");
    printf("7. TYPE 7\n");
    printf("0. QUIT\n");
    printf("Select: ");
}

int getUserChoice() {
    int choice;
    scanf("%d", &choice);
    while (getchar() != '\n');
    return choice;
}


void Query1() {
    printf("------- TYPE 1 -------\n");
    printf("** Which stores currently carry a certain product (by UPC, name, or brand), and how much inventory do they have? **\n");

    char type[20];
    char input[100];
    char query[1000]; 

    printf("Enter product identifier (upc, name, or brand): ");
    fgets(type, sizeof(type), stdin);
    type[strcspn(type, "\n")] = 0;

    // 소문자로 통일(대소문자 무시)
    for (int i = 0; type[i]; i++) {
        if (type[i] >= 'A' && type[i] <= 'Z') {
            type[i] += 'a' - 'A';
        }
    }

    if (strcmp(type, "upc") != 0 && strcmp(type, "name") != 0 && strcmp(type, "brand") != 0) {
        printf("Invalid search type. Please enter 'upc', 'name', or 'brand'.\n");
        return;
    }

    printf("Enter search value: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    if (strcmp(type, "upc") == 0) {
        snprintf(query, sizeof(query),
            "SELECT s.store_id, s.name AS store_name, i.quantity "
            "FROM Inventory i "
            "JOIN Stores s ON i.store_id = s.store_id "
            "WHERE i.upc = '%s';", input);
    } else if (strcmp(type, "name") == 0) {
        snprintf(query, sizeof(query),
            "SELECT s.store_id, s.name AS store_name, i.quantity "
            "FROM Inventory i "
            "JOIN Stores s ON i.store_id = s.store_id "
            "JOIN Products p ON i.upc = p.upc "
            "WHERE p.name = '%s';", input);
    } else if (strcmp(type, "brand") == 0) {
        snprintf(query, sizeof(query),
        "SELECT s.store_id, s.name AS store_name, SUM(i.quantity) AS total_quantity "
        "FROM Inventory i "
        "JOIN Stores s ON i.store_id = s.store_id "
        "JOIN Products p ON i.upc = p.upc "
        "WHERE p.brand LIKE '%s' "
        "GROUP BY s.store_id, s.name;", input);
    }

    if (mysql_query(conn, query)) {
        fprintf(stderr, "Query failed. Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        return;
    }

    int num_fields = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);

    for (int i = 0; i < num_fields; i++) {
        printf("%20s\t", fields[i].name);
    }
    printf("\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%20s\t", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(res);
}


void Query2(){
    printf("------- TYPE 2 -------\n");
    printf("** Which products have the highest sales volume in each store over the past month? **\n");

    MYSQL_RES *res;
    MYSQL_ROW row;

const char *query =
    "WITH RankedSales AS ("
    "    SELECT "
    "        st.store_id, "
    "        s.name AS store_name, "
    "        p.name AS product_name, "
    "        SUM(c.quantity) AS total_sold, "
    "        RANK() OVER (PARTITION BY st.store_id ORDER BY SUM(c.quantity) DESC) AS rnk "
    "    FROM SalesTransaction st "
    "    JOIN Contains c ON st.transaction_id = c.transaction_id "
    "    JOIN Products p ON c.upc = p.upc "
    "    JOIN Stores s ON st.store_id = s.store_id "
    "    WHERE st.date_time >= DATE_SUB(NOW(), INTERVAL 1 MONTH) "
    "    GROUP BY st.store_id, p.upc "
    ") "
    "SELECT store_id, store_name, product_name, total_sold "
    "FROM RankedSales "
    "WHERE rnk = 1 "
    "ORDER BY store_id;";

    
    if (mysql_query(conn, query)) {
        fprintf(stderr, "Query failed. Error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        return;
    }

    int num_fields = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);

    for (int i = 0; i < num_fields; i++) {
        printf("%20s\t", fields[i].name);
    }
    printf("\n");

    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%20s\t", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(res);
}

void Query3(){
    printf("------- TYPE 3 -------\n");
    printf("** Which store has generated the highest overall revenue this quarter? **\n");

    MYSQL_RES *res;
    MYSQL_ROW row;

const char *query = 
            "SELECT s.store_id, s.name AS store_name, SUM(st.total_amount) AS total_revenue "
            "FROM SalesTransaction st "
            "JOIN Stores s ON st.store_id = s.store_id "
            "WHERE QUARTER(st.date_time) = QUARTER(CURDATE()) AND YEAR(st.date_time) = YEAR(CURDATE()) "
            "GROUP BY s.store_id "
            "ORDER BY total_revenue DESC "
            "LIMIT 1;";


    if (mysql_query(conn, query)) {
        fprintf(stderr, "Query failed. Error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        return;
    }

    int num_fields = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);


    for (int i = 0; i < num_fields; i++) {
        printf("%20s\t", fields[i].name);
    }
    printf("\n");

    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%20s\t", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(res);
}

void Query4(){
    printf("------- TYPE 4 -------\n");
    printf("** Which vendor supplies the most products across the chain, and how many total units have been sold? **\n");

    MYSQL_RES *res;
    MYSQL_ROW row;

    const char *query = "SELECT v.vendor_id, v.name AS vendor_name, COUNT(DISTINCT p.upc) AS product_count, SUM(c.quantity) AS total_units_sold "
                        "FROM Vendors V "
                        "JOIN Products p ON v.vendor_id = p.vendor_id "
                        "JOIN Contains c ON p.upc = c.upc "
                        "GROUP BY v.vendor_id "
                        "ORDER BY total_units_sold DESC LIMIT 1;";

    if (mysql_query(conn, query)) {
        fprintf(stderr, "Query failed. Error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        return;
    }

    int num_fields = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);


    for (int i = 0; i < num_fields; i++) {
        printf("%20s\t", fields[i].name);
    }
    printf("\n");

    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%20s\t", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(res);
}


void Query5(){
    printf("------- TYPE 5 -------\n");
    printf("** Which products in each store are below the reorder threshold and need restocking? **\n");

    MYSQL_RES *res;
    MYSQL_ROW row;

    const char *query = "SELECT s.store_id, s.name AS store_name, p.upc, p.name AS product_name, i.quantity, i.reorder_threshold "
                        "FROM Inventory i "
                        "JOIN Stores s ON i.store_id = s.store_id "
                        "JOIN Products p ON i.upc = p.upc "
                        "WHERE i.quantity < i.reorder_threshold "
                        "ORDER BY s.store_id, p.name;";

    if (mysql_query(conn, query)) {
        fprintf(stderr, "Query failed. Error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        return;
    }

    int num_fields = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);


    for (int i = 0; i < num_fields; i++) {
        printf("%20s\t", fields[i].name);
    }
    printf("\n");

    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%20s\t", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(res);
}

void Query6() {
    printf("------- TYPE 6 -------\n");
    printf("** List the top 3 items that loyalty program customers typically purchase with coffee. **\n");

    char product_name[100];
    char query[2000];
    MYSQL_RES *res;
    MYSQL_ROW row;

    printf("Enter a product name: ");
    fgets(product_name, sizeof(product_name), stdin);
    product_name[strcspn(product_name, "\n")] = 0;  
 
    snprintf(query, sizeof(query),
        "SELECT category FROM Products WHERE name = '%s';",
        product_name
    );

    if (mysql_query(conn, query)) {
        fprintf(stderr, "Query failed. Error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        return;
    }

    row = mysql_fetch_row(res);
    if (!row || strcmp(row[0], "coffee") != 0) {
        printf("'%s' is not a coffee product. Please enter a coffee item.\n", product_name);
        mysql_free_result(res);
        return;
    }
    mysql_free_result(res);

    snprintf(query, sizeof(query),
        "SELECT p2.name AS product_name, COUNT(*) AS purchase_count "
        "FROM SalesTransaction st "
        "JOIN Contains c1 ON st.transaction_id = c1.transaction_id "
        "JOIN Products p1 ON c1.upc = p1.upc "
        "JOIN Contains c2 ON st.transaction_id = c2.transaction_id "
        "JOIN Products p2 ON c2.upc = p2.upc "
        "WHERE st.loyalty_id IS NOT NULL "
        "AND p1.name = '%s' "
        "AND p2.name != p1.name "
        "GROUP BY p2.name "
        "ORDER BY purchase_count DESC "
        "LIMIT 3;",
        product_name
    );

    if (mysql_query(conn, query)) {
        fprintf(stderr, "Query failed. Error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        return;
    }

    int num_fields = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);


    for (int i = 0; i < num_fields; i++) {
        printf("%20s\t", fields[i].name);
    }
    printf("\n");

    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%20s\t", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(res);
}


void Query7(){
    printf("------- TYPE 7 -------\n");
    printf("** Among franchise-owned stores, which one offers the widest variety of products, and how does that compare to corporate-owned stores? **\n");

    MYSQL_RES *res;
    MYSQL_ROW row;

    const char *query = 
    "SELECT f.store_id, f.name AS franchise_store, "
    "COUNT(DISTINCT fi.upc) AS franchise_variety, "
    "(SELECT AVG(c_count) "
    " FROM (SELECT COUNT(DISTINCT ci.upc) AS c_count "
    "       FROM Stores cs "
    "       JOIN Inventory ci ON cs.store_id = ci.store_id "
    "       WHERE cs.is_franchise = FALSE "
    "       GROUP BY cs.store_id) AS corporate_counts) AS corporate_avg_variety "
    "FROM Stores f "
    "JOIN Inventory fi ON f.store_id = fi.store_id "
    "WHERE f.is_franchise = TRUE "
    "GROUP BY f.store_id, f.name "
    "ORDER BY franchise_variety DESC "
    "LIMIT 1;";


    if (mysql_query(conn, query)) {
        fprintf(stderr, "Query failed. Error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        return;
    }

    int num_fields = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);


    for (int i = 0; i < num_fields; i++) {
        printf("%15s\t", fields[i].name);
    }
    printf("\n");

    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%15s\t", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(res);
}

void exitProgram(){
    exit(0);
}