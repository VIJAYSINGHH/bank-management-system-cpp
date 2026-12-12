// Bank Management System v2.0 - educational simulation, C++17
// Dependencies: SQLite3 and OpenSSL (libcrypto).
#include <sqlite3.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <memory>
#include <limits>
using Money = std::int64_t;
constexpr Money LIMIT = 100000000000LL;
using std::string;
using std::runtime_error;
struct Statement {
    sqlite3_stmt* p = nullptr;
    Statement(sqlite3* db, const char* sql) {
        if (sqlite3_prepare_v2(db, sql, -1, &p, nullptr)!=SQLITE_OK)
            throw runtime_error(sqlite3_errmsg(db));
    }
    ~Statement(){sqlite3_finalize(p);}
    Statement(const Statement&)=delete;
    void check(int rc){if(rc!=SQLITE_OK) throw runtime_error("Binding failed");}
    void bind(int i, Money n){check(sqlite3_bind_int64(p,i,n));}
    void bind(int i,const string& s){check(sqlite3_bind_text(p,i,s.data(),static_cast<int>(s.size()),SQLITE_TRANSIENT));}
    bool row(){int r=sqlite3_step(p); if(r==SQLITE_ROW)return true; if(r==SQLITE_DONE)return false; throw runtime_error(sqlite3_errmsg(sqlite3_db_handle(p)));}
    Money num(int i){return sqlite3_column_int64(p,i);}
    string str(int i){auto t=sqlite3_column_text(p,i);return t?reinterpret_cast<const char*>(t):"";}
};
string hex(const unsigned char* p,size_t n){const char* h="0123456789abcdef";string s;for(size_t i=0;i<n;++i){s+=h[p[i]>>4];s+=h[p[i]&15];}return s;}
string hashPassword(const string& password,const string& salt){unsigned char out[32];if(!PKCS5_PBKDF2_HMAC(password.data(),static_cast<int>(password.size()),reinterpret_cast<const unsigned char*>(salt.data()),static_cast<int>(salt.size()),600000,EVP_sha256(),32,out))throw runtime_error("Password hashing failed");return hex(out,32);}
string salt(){unsigned char b[16];if(RAND_bytes(b,16)!=1)throw runtime_error("Random generation failed");return hex(b,16);}
string format(Money n){std::ostringstream s;s<<"INR "<<n/100<<'.'<<std::setw(2)<<std::setfill('0')<<n%100;return s.str();}
Money parseMoney(const string& s){if(s.empty()||s.size()>16)throw runtime_error("Invalid amount");Money whole=0,frac=0;int digits=0;bool dot=false,any=false;for(char c:s){if(c=='.'&&!dot){dot=true;continue;}if(c<'0'||c>'9')throw runtime_error("Invalid amount");any=true;if(dot){if(++digits>2)throw runtime_error("Use at most two decimal places");frac=frac*10+c-'0';}else{whole=whole*10+c-'0';if(whole>LIMIT/100)throw runtime_error("Amount too large");}}if(!any)throw runtime_error("Invalid amount");Money n=whole*100+frac*(digits==1?10:1);if(n>LIMIT)throw runtime_error("Amount too large");return n;}
class Bank {
    struct Close {void operator()(sqlite3* p)const{sqlite3_close(p);}};
    std::unique_ptr<sqlite3,Close> db;
    sqlite3* d(){return db.get();}
    void exec(const char* sql){if(sqlite3_exec(d(),sql,nullptr,nullptr,nullptr)!=SQLITE_OK)throw runtime_error(sqlite3_errmsg(d()));}
    template<class F> void atomic(F f){exec("BEGIN IMMEDIATE");try{f();exec("COMMIT");}catch(...){sqlite3_exec(d(),"ROLLBACK",nullptr,nullptr,nullptr);throw;}}
    void change(Money id,Money delta){Statement q(d(),"UPDATE accounts SET balance=balance+? WHERE id=? AND balance+? BETWEEN 0 AND 100000000000");q.bind(1,delta);q.bind(2,id);q.bind(3,delta);q.row();if(sqlite3_changes(d())!=1)throw runtime_error("Account missing, insufficient funds or balance limit exceeded");}
    void log(Money id,const string& type,Money amount,Money peer=0){Statement q(d(),"INSERT INTO ledger(account,type,amount,peer) VALUES(?,?,?,?)");q.bind(1,id);q.bind(2,type);q.bind(3,amount);q.bind(4,peer);q.row();}
    static void positive(Money n){if(n<=0||n>LIMIT)throw runtime_error("Amount must be positive and within limit");}
public:
    explicit Bank(const char* path){sqlite3* raw=nullptr;int rc=sqlite3_open(path,&raw);db.reset(raw);if(rc!=SQLITE_OK)throw runtime_error("Cannot open database");sqlite3_busy_timeout(d(),5000);exec("PRAGMA foreign_keys=ON; CREATE TABLE IF NOT EXISTS accounts(id INTEGER PRIMARY KEY AUTOINCREMENT,name TEXT NOT NULL,salt TEXT NOT NULL,hash TEXT NOT NULL,balance INTEGER NOT NULL CHECK(balance BETWEEN 0 AND 100000000000)); CREATE TABLE IF NOT EXISTS ledger(id INTEGER PRIMARY KEY,account INTEGER NOT NULL REFERENCES accounts(id),type TEXT NOT NULL,amount INTEGER NOT NULL CHECK(amount>0),peer INTEGER NOT NULL,created TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP); CREATE INDEX IF NOT EXISTS ledger_account ON ledger(account,id);");}
    Money create(const string& name,const string& password,Money initial){if(name.empty()||name.size()>100||password.size()<8||password.size()>128||initial<0||initial>LIMIT)throw runtime_error("Use a name, password of 8-128 characters and valid deposit");auto s=salt();auto h=hashPassword(password,s);Money id=0;atomic([&]{Statement q(d(),"INSERT INTO accounts(name,salt,hash,balance) VALUES(?,?,?,?)");q.bind(1,name);q.bind(2,s);q.bind(3,h);q.bind(4,initial);q.row();id=sqlite3_last_insert_rowid(d());if(initial)log(id,"OPENING",initial);});return id;}
bool login(Money id, const string& password) {
        if (password.size() < 8 || password.size() > 128)
            return false;

        Statement q(d(), "SELECT salt,hash FROM accounts WHERE id=?");
        q.bind(1, id);

        bool exists = q.row();
        string s = exists ? q.str(0) : string(32, '0');
        string stored = exists ? q.str(1) : string(64, '0');
        string h = hashPassword(password, s);

        bool valid = stored.size() == h.size() &&
            CRYPTO_memcmp(stored.data(), h.data(), h.size()) == 0;

        return exists && valid;
    }
    Money balance(Money id){Statement q(d(),"SELECT balance FROM accounts WHERE id=?");q.bind(1,id);if(!q.row())throw runtime_error("Account missing");return q.num(0);}
    void deposit(Money id,Money n){positive(n);atomic([&]{change(id,n);log(id,"DEPOSIT",n);});}
    void withdraw(Money id,Money n){positive(n);atomic([&]{change(id,-n);log(id,"WITHDRAWAL",n);});}
    void transfer(Money from,Money to,Money n){positive(n);if(from==to)throw runtime_error("Choose a different recipient");atomic([&]{change(from,-n);change(to,n);log(from,"TRANSFER OUT",n,to);log(to,"TRANSFER IN",n,from);});}
    void history(Money id){Statement q(d(),"SELECT created,type,amount,peer FROM ledger WHERE account=? ORDER BY id DESC");q.bind(1,id);while(q.row()){std::cout<<q.str(0)<<" UTC | "<<q.str(1)<<" | "<<format(q.num(2));if(q.num(3))std::cout<<" | Account "<<q.num(3);std::cout<<'\n';}}
};
string input(const char* prompt){std::cout<<prompt;string s;if(!std::getline(std::cin,s))throw std::ios_base::failure("End of input");return s;}
Money accountId(){auto s=input("Account number: ");if(s.empty()||s.size()>18||s.find_first_not_of("0123456789")!=string::npos)throw runtime_error("Invalid account number");return std::stoll(s);}
Money amount(){return parseMoney(input("Amount (INR): "));}
void session(Bank& b,Money id){for(;;){try{auto c=input("\n1 Deposit | 2 Withdraw | 3 Balance | 4 History | 5 Transfer | 0 Logout\n> ");if(c=="0")return;if(c=="1")b.deposit(id,amount());else if(c=="2")b.withdraw(id,amount());else if(c=="3")std::cout<<format(b.balance(id))<<'\n';else if(c=="4")b.history(id);else if(c=="5"){std::cout<<"Recipient\n";auto to=accountId();b.transfer(id,to,amount());}else throw runtime_error("Invalid option");if(c=="1"||c=="2"||c=="5")std::cout<<"Transaction successful\n";}catch(const std::ios_base::failure&){throw;}catch(const std::exception& e){std::cout<<"Error: "<<e.what()<<'\n';}}}
void test(){Bank b(":memory:");auto a=b.create("Alice","demo-pass-1",10000),c=b.create("Bob","demo-pass-2",0);auto require=[](bool ok){if(!ok)throw runtime_error("Test failed");};require(b.login(a,"demo-pass-1")&&!b.login(a,"wrong"));b.deposit(a,500);b.withdraw(a,100);b.transfer(a,c,400);require(b.balance(a)==10000&&b.balance(c)==400);bool rejected=false;try{b.transfer(a,9999,100);}catch(const runtime_error&){rejected=true;}require(rejected&&b.balance(a)==10000);rejected=false;try{b.withdraw(a,10001);}catch(const runtime_error&){rejected=true;}require(rejected&&b.balance(a)==10000);require(parseMoney("12.34")==1234);std::cout<<"Self-tests passed\n";}
int main(int argc,char** argv){try{if(argc==2&&string(argv[1])=="--test"){test();return 0;}Bank b("bank.db");std::cout<<"BANK MANAGEMENT SYSTEM v2.0 | Educational simulation\nUse fictional data only. Password input is visible.\n";for(;;){try{auto c=input("\n1 Create account | 2 Login | 0 Exit\n> ");if(c=="0")return 0;if(c=="1"){auto name=input("Name: ");auto pw=input("Demo password: ");auto n=amount();std::cout<<"Account created: "<<b.create(name,pw,n)<<'\n';}else if(c=="2"){auto id=accountId();if(b.login(id,input("Demo password: ")))session(b,id);else std::cout<<"Invalid credentials\n";}else std::cout<<"Invalid option\n";}catch(const std::ios_base::failure&){return 0;}catch(const std::exception& e){std::cout<<"Error: "<<e.what()<<'\n';}}}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
