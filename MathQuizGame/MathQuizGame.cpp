#include <iostream>   
#include <cstdlib>    
#include <ctime> 

using namespace std;

enum enQuestionsLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };

enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };
struct stQuestion
{
    int num1 = 0;
    int num2 = 0;
    enOperationType opptyp;
    enQuestionsLevel leveltyp;
    int correctanswer = 0;
    int useranswer = 0;

};
struct stQuizz
{
    stQuestion qlist[100];
    short numofques;
    enQuestionsLevel leveltyp;
    enOperationType oppt;
    short Numofcorrect = 0;
    short Numofwrong = 0;
    bool Ispass = false;
};
int random(int from, int to)
{
    return rand() % (to - from + 1) + from;
}
int  readnumofques()
{
    int num;
    cout << "how many question ?";
    cin >> num;
    return num;
}
enQuestionsLevel readleveltype()
{
    short level;
    do
    {
        cout << "enter level [1]=EasyLevel,[2]=MedLevel,[3]=HardLevel,[4]=Mix";
        cin >> level;
    } while (level < 1 || level>4);
    return (enQuestionsLevel)level;

}
enOperationType readopp()
{
    short opp;
    do
    {
        cout << "enter opp [1]=Add,[2]=Sub,[3]=Mult,[4]=Div,[5]=MixOp";
        cin >> opp;
    } while (opp < 1 || opp>5);

    return (enOperationType)opp;
}
int SimpleCalculator(int num1, int num2, enOperationType oppt)
{
    switch (oppt)
    {
    case enOperationType::Add:
        return num1 + num2;
    case enOperationType::Sub:
        return num1 - num2;
    case enOperationType::Mult:
        return num1 * num2;
    case enOperationType::Div:
        return (num2 != 0) ? (num1 / num2) : 0;
    default:
        return num1 + num2;
    }
}
stQuestion generateques(enOperationType oppt, enQuestionsLevel leveltyp)
{
    stQuestion question;
    if (leveltyp == enQuestionsLevel::Mix)
        leveltyp = (enQuestionsLevel)random(1, 3);
    if (oppt == enOperationType::MixOp)
        oppt = (enOperationType)random(1, 4);
    question.opptyp = oppt;
    switch (leveltyp)
    {
    case enQuestionsLevel::EasyLevel:
        question.num1 = random(1, 10);
        question.num2 = random(1, 10);
        break;
    case enQuestionsLevel::MedLevel:
        question.num1 = random(10, 20);
        question.num2 = random(10, 20);
        break;
    case enQuestionsLevel::HardLevel:
        question.num1 = random(20, 30);
        question.num2 = random(20, 30);
        break;
    }
    question.correctanswer = SimpleCalculator(question.num1, question.num2, question.opptyp);
    question.leveltyp = leveltyp;

    return question;
}
string GetOpTypeSymbol(enOperationType oppt)
{
    switch (oppt)
    {
    case enOperationType::Add:
        return "+";
    case enOperationType::Sub:
        return "-";
    case enOperationType::Mult:
        return "x";
    case enOperationType::Div:
        return "/";
    default:
        return "Mix";
    }
}
void SetScreenColor(bool right)
{
    if (right)
        system("color 2F");
    else
    {
        system("color 4F");
    }
}
void askandcorrectques(stQuizz& quiz)
{
    for (short quesnum = 0; quesnum < quiz.numofques; quesnum++)
    {
        cout << "quesnum[" << quesnum + 1 << "/" << quiz.numofques << "]\n";
        cout << quiz.qlist[quesnum].num1 << " "
            << GetOpTypeSymbol(quiz.qlist[quesnum].opptyp) << " "
            << quiz.qlist[quesnum].num2 << "=";

        cin >> quiz.qlist[quesnum].useranswer;

        if (quiz.qlist[quesnum].useranswer == quiz.qlist[quesnum].correctanswer)
        {
            SetScreenColor(true);
            cout << "correct\n";
            quiz.Numofcorrect++;
        }
        else
        {
            SetScreenColor(false);
            cout << "wrong\n";
            quiz.Numofwrong++;
        }









    }
    quiz.Ispass = (quiz.Numofcorrect >= quiz.Numofwrong);

}

void playgame()
{
    stQuizz quiz;
    quiz.numofques = readnumofques();
    quiz.leveltyp = readleveltype();
    quiz.oppt = readopp();

    for (int ques = 0; ques < quiz.numofques; ques++)
    {
        quiz.qlist[ques] = generateques(quiz.oppt, quiz.leveltyp);
    }
    askandcorrectques(quiz);
    cout << "\n ---------- final result-------------\n";
    cout << " wronganswer:  " << quiz.Numofwrong
        << "rightanswer:  " << quiz.Numofcorrect
        << "\n";
    cout << "-------result is------ \n ";
    cout << (quiz.Ispass ? " you passed the quiz" : " you failed the quiz\n ");

}

void StartGame()
{
    short PlayAgain = 'y';
    do
    {
        playgame();
        cout << "\n do you want play again?";
        cin >> PlayAgain;

    } while (PlayAgain == 'y' || PlayAgain == 'Y');
}


int main()
{
    srand((unsigned)time(NULL));
    StartGame();

    return 0;
}