//東京都立大学機械システム工学科の卒業単位管理システム


#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

struct Course
{
    string name = "";
    int credits = 0;
    int group = 0;
};


void addCourse(vector<Course>& courses)
{
    Course c;

    cout << "\n=== 科目登録 ===" << endl;

    // 科目名
    cout << "科目名：";
    cin.ignore();
    getline(cin, c.name);

    // 単位数
    cout << "単位数：";
    cin >> c.credits;

    // 区分
    cout << "1. 教養・基盤科目・キャリア教育" << endl;
    cout << "2. 基礎ゼミナール" << endl;
    cout << "3. 情報リテラシー実践Ⅰ" << endl;
    cout << "4. 基礎英語科目" << endl;
    cout << "5. 未修言語・選択英語" << endl;
    cout << "6. 情報リテラシー実践Ⅱ" << endl;
    cout << "7. 保健体育科目" << endl;
    cout << "8. 理系共通基礎（必修）" << endl;
    cout << "9. 理系共通基礎（選択）" << endl;
    cout << "10. 知能/生体機械応用実験" << endl;
    cout << "11. 機械システム特別研究" << endl;
    cout << "12. コース共通基礎・コース共通専門・コース専門" << endl;
    cout << "13. その他専門教育科目" << endl;
    cout << "番号：";
    cin >> c.group;

   

    // 登録
    courses.push_back(c);

    cout << "\n科目を登録しました！" << endl;
}

void displayCourses(const vector<Course>& courses)
{
    cout << "\n================== 科目一覧 ==================\n";

    if (courses.empty())
    {
        cout << "登録されている科目はありません。\n";
        return;
    }

    cout << left
        << setw(5) << "No."
        << setw(30) << "科目名"
        << setw(8) << "単位"
        << setw(40) << "科目群"
        
        << endl;

    cout << "--------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < courses.size(); i++)
    {
        string groupName;

        switch (courses[i].group)
        {
        case 1:
            groupName = "教養・基盤・キャリア教育";
            break;

        case 2:
            groupName = "基礎ゼミナール";
            break;

        case 3:
            groupName = "情報リテラシー実践Ⅰ";
            break;

        case 4:
            groupName = "基礎英語科目";
            break;

        case 5:
            groupName = "未修言語・選択英語";
            break;

        case 6:
            groupName = "情報リテラシー実践Ⅱ";
            break;

        case 7:
            groupName = "保健体育科目";
            break;

        case 8:
            groupName = "理系共通基礎（必修）";
            break;

        case 9:
            groupName = "理系共通基礎（選択）";
            break;

        case 10:
            groupName = "知能／生体機械応用実験";
            break;

        case 11:
            groupName = "機械システム特別研究";
            break;

        case 12:
            groupName = "コース共通基礎・共通専門・コース専門";
            break;

        case 13:
            groupName = "その他専門教育科目";
            break;

        default:
            groupName = "不明";
        }

        cout << left
            << setw(5) << i + 1
            << setw(30) << courses[i].name
            << setw(8) << courses[i].credits
            << setw(40) << groupName
            
            << endl;
    }

    cout << "======================================================================================\n";
}
void deleteCourse(vector<Course>& courses) {

    if (courses.empty()) {
        cout << "\n登録されている科目はありません。\n";
        return;
    }

    // 一覧表示
    displayCourses(courses);

    int number;

    cout << "\n削除したい科目番号を入力してください：";
    cin >> number;

    // 入力チェック
    if (number < 1 || number > courses.size()) {
        cout << "無効な番号です。" << endl;
        return;
    }

    // 削除
    courses.erase(courses.begin() + number - 1);

    cout << "科目を削除しました！" << endl;
}

void saveData(const vector<Course>& courses)
{
    ofstream fout("courses.txt");

    if (!fout)
    {
        cout << "ファイルを作成できませんでした。" << endl;
        return;
    }

    for (const Course& c : courses)
    {
        fout << c.name << endl;
        fout << c.credits << endl;
        fout << c.group << endl;
        
    }

    fout.close();

    cout << "データを保存しました！" << endl;
}

void loadData(vector<Course>& courses)
{
    ifstream fin("courses.txt");

    if (!fin)
    {
        cout << "保存データがありません。" << endl;
        return;
    }

    courses.clear();

    Course c;

    while (getline(fin, c.name))
    {
        fin >> c.credits;
        fin >> c.group;
      
        fin.ignore();

        courses.push_back(c);
    }

    fin.close();

    cout << "データを読み込みました！" << endl;
}

void printProgressBar(int current, int required)
{
    const int BAR_WIDTH = 20;

    // 達成率
    double rate = (double)current / required;

    if (rate > 1.0)
        rate = 1.0;

    int filled = static_cast<int>(rate * BAR_WIDTH);

    cout << "[";

    for (int i = 0; i < BAR_WIDTH; i++)
    {
        if (i < filled)
            cout << "■";
        else
            cout << "□";
    }

    cout << "] ";
}

void checkGraduation(const vector<Course>& courses)
{
    // 各科目群の取得単位
    int liberal = 0;
    int seminar = 0;
    int info1 = 0;
    int english = 0;

    int language = 0;
    int info2 = 0;
    int sports = 0;

    int scienceRequired = 0;
    int scienceElective = 0;

    int experiment = 0;
    int research = 0;
    int courseMajor = 0;
    int otherProfessional = 0;

    // 単位を集計
    for (const Course& c : courses)
    {
        switch (c.group)
        {
        case 1: liberal += c.credits; break;
        case 2: seminar += c.credits; break;
        case 3: info1 += c.credits; break;
        case 4: english += c.credits; break;
        case 5: language += c.credits; break;
        case 6: info2 += c.credits; break;
        case 7: sports += c.credits; break;
        case 8: scienceRequired += c.credits; break;
        case 9: scienceElective += c.credits; break;
        case 10: experiment += c.credits; break;
        case 11: research += c.credits; break;
        case 12: courseMajor += c.credits; break;
        case 13: otherProfessional += c.credits; break;
        }
    }

    // 合計単位
    int scienceTotal = scienceRequired + scienceElective;

    int professional66 =
        experiment +
        research +
        courseMajor;

    int professional80 =
        professional66 +
        otherProfessional;

    int total104 =
        professional80 +
        language +
        info2 +
        sports +
        scienceTotal;

    int totalCredits =
        liberal +
        seminar +
        info1 +
        english +
        language +
        info2 +
        sports +
        scienceRequired +
        scienceElective +
        experiment +
        research +
        courseMajor +
        otherProfessional;

    cout << "\n================ 卒業判定 =================\n";

    auto printResult = [](string name, int current, int required)
        {
            cout << left << setw(40) << name;

            // 進捗バー表示
            printProgressBar(current, required);

            cout << current << " / " << required << " 単位";

            if (current >= required)
                cout << "  ○達成";
            else
                cout << "  あと" << required - current << "単位";

            cout << endl;
        };

    printResult("教養・基盤・キャリア教育", liberal, 14);
    printResult("基礎ゼミナール", seminar, 2);
    printResult("情報リテラシー実践Ⅰ", info1, 2);
    printResult("基礎英語科目", english, 8);

    printResult("理系共通基礎（必修）", scienceRequired, 18);
    printResult("理系共通基礎（選択）", scienceElective, 2);
    printResult("理系共通基礎 合計", scienceTotal, 20);

    printResult("知能／生体機械応用実験", experiment, 2);
    printResult("機械システム特別研究", research, 8);
    printResult("コース共通・コース専門", courseMajor, 56);

    cout << "----------------------------------------------------------" << endl;

    printResult("コース共通科目要件(66単位以上)", professional66, 66);
    printResult("専門教育科目要件(80単位以上)", professional80, 80);
    printResult("専門教育，基盤科目要件(104単位以上)", total104, 104);
    printResult("総取得単位", totalCredits, 130);

    cout << "==========================================================\n";

    bool graduate =
        liberal >= 14 &&
        seminar >= 2 &&
        info1 >= 2 &&
        english >= 8 &&
        scienceRequired >= 18 &&
        scienceElective >= 2 &&
        scienceTotal >= 20 &&
        experiment >= 2 &&
        research >= 8 &&
        courseMajor >= 56 &&
        professional66 >= 66 &&
        professional80 >= 80 &&
        total104 >= 104&&
        totalCredits >= 130;

    if (graduate)
    {
        cout << "\n★★ 卒業要件を満たしています！ ★★" << endl;
    }
    else
    {
        cout << "\n卒業要件を満たしていません。" << endl;
    }
}

// ③ メイン関数
int main() {

    vector<Course> courses;
    int menu;

    while (true) {

        cout << "==============================" << endl;
        cout << " 卒業単位管理システム" << endl;
        cout << "==============================" << endl;
        cout << "1. 科目追加" << endl;
        cout << "2. 科目一覧" << endl;
        cout << "3. 科目削除" << endl;
        cout << "4. 卒業判定" << endl;
        cout << "5. データ保存" << endl;
        cout << "6. データ読込" << endl;
        cout << "0. 終了" << endl;
        cout << "選択：";
        cin >> menu;

        switch (menu) {

        case 1:
            addCourse(courses);
            break;

        case 2:
            displayCourses(courses);
            break;

        case 3:
            deleteCourse(courses);
            break;

        case 4:
            checkGraduation(courses);
            break;

        case 5:
            saveData(courses);
            break;

        case 6:
            loadData(courses);
            break;

        case 0:
            return 0;

        default:
            cout << "入力が正しくありません。" << endl;
        }

        cout << endl;
    }
}
   

