-- drop table Contains;
-- drop table Inventory;
-- drop table SalesTransaction;
-- drop table Customers;
-- drop table Products;
-- drop table Stores;
-- drop table Vendors;


USE store;

CREATE TABLE Stores (
    store_id char(5) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    address VARCHAR(100) NOT NULL,
    open_hour TIME NOT NULL,
    close_hour TIME NOT NULL,
    is_franchise BOOLEAN NOT NULL
);

CREATE TABLE Vendors (
    vendor_id char(5) PRIMARY KEY,
    name VARCHAR(50) NOT NULL UNIQUE,
    contact VARCHAR(100) NOT NULL
);

CREATE TABLE Products (
    upc CHAR(13) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    brand VARCHAR(30) NOT NULL,
    price INT NOT NULL CHECK (price >= 0),
    size VARCHAR(20) NOT NULL,
    category VARCHAR(30) NOT NULL,
    vendor_id char(5) NOT NULL,
    FOREIGN KEY (vendor_id) REFERENCES Vendors(vendor_id)
);

CREATE TABLE Inventory (
    store_id char(5),
    upc CHAR(13),
    quantity INT NOT NULL CHECK (quantity >= 0),
    reorder_threshold INT NOT NULL CHECK (reorder_threshold >= 0),
    last_restock_date DATE,
    PRIMARY KEY (store_id, upc),
    FOREIGN KEY (store_id) REFERENCES Stores(store_id),
    FOREIGN KEY (upc) REFERENCES Products(upc)
);

CREATE TABLE Customers (
    loyalty_id char(7) PRIMARY KEY,
    name VARCHAR(20) NOT NULL,
    phone CHAR(13) NOT NULL UNIQUE
);

CREATE TABLE SalesTransaction (
    transaction_id char(7) PRIMARY KEY,
    date_time DATETIME NOT NULL,
    total_amount INT NOT NULL CHECK (total_amount >= 0),
    payment_method VARCHAR(10) NOT NULL,
    store_id char(5) NOT NULL,
    loyalty_id char(7),
    FOREIGN KEY (store_id) REFERENCES Stores(store_id),
    FOREIGN KEY (loyalty_id) REFERENCES Customers(loyalty_id)
);


CREATE TABLE Contains (
    transaction_id char(7),
    upc CHAR(13),
    quantity INT NOT NULL CHECK (quantity > 0),
    PRIMARY KEY (transaction_id, upc),
    FOREIGN KEY (transaction_id) REFERENCES SalesTransaction(transaction_id),
    FOREIGN KEY (upc) REFERENCES Products(upc)
);






