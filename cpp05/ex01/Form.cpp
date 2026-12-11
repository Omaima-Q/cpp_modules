#include "Form.hpp"

/* ---------- exceptions ---------- */

const char *Form::GradeTooHighException::what() const throw()
{
	return "grade is too high";
}

const char *Form::GradeTooLowException::what() const throw()
{
	return "grade is too low";
}

/* ---------- canonical form ---------- */

Form::Form(const std::string &name, int gradeToSign, int gradeToExec)
	: _name(name), _signed(false), _gradeToSign(gradeToSign), _gradeToExec(gradeToExec)
{
	if (gradeToSign < 1 || gradeToExec < 1)
		throw GradeTooHighException();
	if (gradeToSign > 150 || gradeToExec > 150)
		throw GradeTooLowException();
}

Form::Form(const Form &other)
	: _name(other._name), _signed(other._signed),
	  _gradeToSign(other._gradeToSign), _gradeToExec(other._gradeToExec)
{
}

// All members but _signed are const, so only the signed status can be copied.
Form &Form::operator=(const Form &other)
{
	if (this != &other)
		_signed = other._signed;
	return *this;
}

Form::~Form()
{
}

/* ---------- getters ---------- */

const std::string &Form::getName() const
{
	return _name;
}

bool Form::isSigned() const
{
	return _signed;
}

int Form::getGradeToSign() const
{
	return _gradeToSign;
}

int Form::getGradeToExec() const
{
	return _gradeToExec;
}

/* ---------- signing ---------- */

void Form::beSigned(const Bureaucrat &b)
{
	if (b.getGrade() > _gradeToSign) // bigger number = lower grade
		throw GradeTooLowException();
	_signed = true;
}

/* ---------- output ---------- */

std::ostream &operator<<(std::ostream &out, const Form &f)
{
	out << "Form " << f.getName()
		<< " [" << (f.isSigned() ? "signed" : "unsigned") << "]"
		<< ", grade to sign: " << f.getGradeToSign()
		<< ", grade to execute: " << f.getGradeToExec();
	return out;
}
