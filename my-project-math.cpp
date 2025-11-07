#include <iostream> 
#include <cstdlib>  
#include <ctime>    
 
using namespace std;

enum enQuestionsLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };

enum enOperationType {	Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5};

int RandomNumber(int From, int To)
{
	return rand() % (To - From + 1) + From;
}

string GetOpTypeSymbol (enOperationType OpType) {

	switch (OpType)
	{
	case Add:
		return "+";
	case Sub:
		return "-";
	case Mult:
		return "x";
	case Div:
		return "/";
	case MixOp:
		return "Mix";
	default:
		return "+";
	}


}

enOperationType GetRandomOperationType() {

	return (enOperationType)RandomNumber(1, 4);
}


string GetQuestionLevelText(enQuestionsLevel QuestionsLevel) {

	string arrQuestionsLevel[4] = { "EasyLevel, MedLevel , HardLevel , Mix " };

	return  (arrQuestionsLevel[QuestionsLevel - 1]);



}

void SetScreenColor(bool Right) {

	if (Right)
		system("color 2F"); // Green for correct answers.
	else
	{
		system("color 4F"); // Red for incorrect answers.
		cout << "\a"; // Plays an alert sound.
	}

}

int SimpleCalc(int num1, int num2, enOperationType OpType) {

	switch (OpType)
	{
	case Add:
		return num1 + num2;
	case Sub:
		return num1 - num2;
	case Mult:
		return num1 * num2;
	case Div:
		return (num1 != 0) ? (num1 / num2) : 0;
	default:
		return num1 + num2;
	}

}


struct stQuestion
{
	int num1 = 0;
	int num2 = 0;
	enOperationType OpType;
	enQuestionsLevel QuestionsLevel;
	int CorrectAnswer = 0;
	int PlayerAnswer = 0;
	bool AnswerResult = false;

};

struct stQuizz {

	stQuestion QuestionList[100];
	short NumOfQuestions;
	enOperationType OpType;
	enQuestionsLevel QuestionsLevel;
	short NumberOfWrongAnswers = 0;
	short NumberOfRigthAnswers = 0;
	bool isPass = false;


};

stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel, enOperationType OperationType)
{

stQuestion Question;

if (QuestionLevel==enQuestionsLevel::Mix)
{
	QuestionLevel=(enQuestionsLevel)RandomNumber(1, 3);
}

if (OperationType == enOperationType::MixOp)
OperationType = GetRandomOperationType();

Question.OpType = OperationType;

switch (QuestionLevel)
{
case EasyLevel:
	Question.num1 = RandomNumber(1, 10);
	Question.num2 = RandomNumber(1, 10);

	Question.CorrectAnswer = SimpleCalc(Question.num1, Question.num2, Question.OpType);
	Question.QuestionsLevel = QuestionLevel;
	return Question;

case MedLevel:
	Question.num1 = RandomNumber(10, 50);
	Question.num2 = RandomNumber(10, 50);

	Question.CorrectAnswer = SimpleCalc(Question.num1, Question.num2, Question.OpType);
	Question.OpType = OperationType;
	return Question;
case HardLevel:
	Question.num1 = RandomNumber(50, 100);
	Question.num2 = RandomNumber(50, 100);

	Question.CorrectAnswer = SimpleCalc(Question.num1, Question.num2, Question.OpType);
	Question.OpType = OperationType;
	return Question;
}

return Question;

}

void PrintQuestions(stQuizz& Quizz , short QuestionNumber) {

	cout << endl;
	cout << "\nQuestions [" << QuestionNumber + 1 << "/" << Quizz.NumOfQuestions << "]\n\n";

	cout << Quizz.QuestionList[QuestionNumber].num1 << " "
		<< GetOpTypeSymbol(Quizz.QuestionList[QuestionNumber].OpType) << " "
		<< Quizz.QuestionList[QuestionNumber].num2 << " = ";

	cin >> Quizz.QuestionList[QuestionNumber].PlayerAnswer;

}

void AskAndCorrectQuestionListAnswers(stQuizz & Quizz) {

	for (short QuestionNumber = 0; QuestionNumber < Quizz.NumOfQuestions; QuestionNumber++)
	{
		PrintQuestions(Quizz, QuestionNumber);

		if (Quizz.QuestionList[QuestionNumber].PlayerAnswer == Quizz.QuestionList[QuestionNumber].CorrectAnswer)
		{
			cout << "Correct!\n";
			Quizz.NumberOfRigthAnswers++;
			

		}
		else
			cout << "Wrong! Correct Answer: " << Quizz.QuestionList[QuestionNumber].CorrectAnswer << endl;
		Quizz.NumberOfWrongAnswers++;
		
		 
	}

	Quizz.isPass = (Quizz.NumberOfRigthAnswers > Quizz.NumberOfWrongAnswers);
}

int AskNumOfQuetions()
{
	int NumOfQuetions = 0;
	do
	{
		cout << "Enter How Many Quetion Do you wand From 1 to 10: ";
		cin >> NumOfQuetions;

	} while (NumOfQuetions<1|| NumOfQuetions>10);
	return NumOfQuetions;
}

enQuestionsLevel AskQuetionsLevel()
{
	short numQuetionsLevel;

	do
	{
		cout << "Enter Questions Level from: EasyLevel 1, MedLevel 2, HardLevel 3, Mix 4: ";
		cin >> numQuetionsLevel;

	} while (numQuetionsLevel < 1 || numQuetionsLevel > 4);

	return (enQuestionsLevel)numQuetionsLevel;
}


enOperationType AskOpType()
{
	short AskOpType  ;
	do
	{
		cout << "Enter The Operation Type Do you want Play With: Add 1, Sub 2, Mult 3, Div 4, MixOp 5 ? ";
		cin >> AskOpType;

	} while (AskOpType < 1 || AskOpType>5);

	return (enOperationType) AskOpType;


}

string PrintQuestionLevel(enQuestionsLevel QuestionLevel) {

	string arrQuestionLevel[4] = { "EasyLevel", "MedLevel" , "HardLevel" , "Mix" };
	return (arrQuestionLevel[QuestionLevel - 1] );
}

void PrintQuizzResult(stQuizz Quizz) {
	cout << endl;
	cout << "--------------------------\n\n";
	cout << "\nQuiz Completed! Right Answers: " << Quizz.NumberOfRigthAnswers<<endl;
	cout << "Wrong Answers: " << Quizz.NumberOfWrongAnswers << endl;
	cout << "Num Of Questions " << Quizz.NumOfQuestions << endl;
	cout << "The Question Level is : " << PrintQuestionLevel(Quizz.QuestionsLevel) << endl;
	cout << "OpType " << GetOpTypeSymbol(Quizz.OpType) << endl;
	cout << "Num Of Right Answers: " << Quizz.NumberOfRigthAnswers << endl;
	cout<<"Num Of Wrong Answers: " << Quizz.NumberOfWrongAnswers << endl;
	cout << "---------------------------\n\n";

	if (Quizz.isPass)
	{
		cout << "You Passed the Quiz!\n";
		SetScreenColor(true);
	}
	else
	{
		cout << "You Failed the Quiz!\n";
		SetScreenColor(0);
	}

}

void PlayMathGame() {

	stQuizz Quizz;

	Quizz.NumOfQuestions = AskNumOfQuetions();
	Quizz.QuestionsLevel = AskQuetionsLevel();
	Quizz.OpType = AskOpType();

	for (short QuestionNumber = 0; QuestionNumber < Quizz.NumOfQuestions; QuestionNumber++)
	{
		Quizz.QuestionList[QuestionNumber] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
		
	}
	AskAndCorrectQuestionListAnswers(Quizz);

	PrintQuizzResult(Quizz);
}


void ResatScreen() {

	system("cls");
	system("color 0F");

}

void StartGame() {

	char PlayAgain = 'Y';
	do
	{
		ResatScreen();  // Clear the screen before starting a new game.
		PlayMathGame();
		cout << "\nDo you want to play again? (Y/N): ";
		cin >> PlayAgain;

	} while ((PlayAgain == 'Y' || PlayAgain == 'y'));

}

int main() {

	srand((unsigned)time(NULL));
	StartGame();  
	return 0;

}