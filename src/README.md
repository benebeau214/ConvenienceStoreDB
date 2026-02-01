데이터베이스시스템 Project 2

실습 환경 : Windows

사용한 애플리케이션 : VS Code / MySQL server / MySQL workbench / MySQL Connector C

사용 언어 : C언어
----------------------------------------------------------------------------------------------------------

Windows 환경이라 추가적으로 적용한 점

1. MySQL Connector C 설치 & 컴파일 명령어 

 g++ main.cpp -o main or gcc main.cpp -o main가 아닌

추가적으로 설치한 Connector C의 path를 컴파일 명령어에 추가해서 컴파일했습니다.

gcc main.c -o main -I"C:\Program Files\MySQL\MySQL Connector C 6.1\include" -L"C:\Program Files\MySQL\MySQL Connector C 6.1\lib" -lmysql

2. main.c가 있는 폴더에 Connector C에서 가져온 libmysql.dll이 있어야 실행파일이 정상적으로 실행됩니다.

3. main.c에서 SSL을 비활성해주었습니다.

-----------------------------------------------------------------------------------------------------------

컴파일 후 생성된 파일을 실행하면 TYPE 1~7의 번호를 입력해서 쿼리를 선택할 수 있는 메뉴 화면이 출력됩니다.

2~5번, 7번은 별도의 추가 입력 없이 바로 결과가 출력됩니다.

1을 선택하면 upc, name, brand 중 하나를 입력해야합니다. 이후 upc, name, brand 각자에 맞는 값을 입력합니다.
입력할 수 있는 값들은 sample_data.sql 파일의 Products 부분에서 확인할 수 있습니다.

6을 선택하면 특정 커피 제품의 이름을 입력해야합니다.
sample_data.sql에서 Products 데이터 중 커피에 해당하는 제품은 'Cantata sweet americano'와 'Maxim T.O.P smoky latte' 두 개 제품이 있습니다. 커피가 아닌 제품을 입력하면 아예 결과가 나오지 않게 했습니다.



