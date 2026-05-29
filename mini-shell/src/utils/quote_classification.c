#include "../../includes/char_classification.h"

/**
 * @brief The manual defines quotes as " and '.
 * (We don't care about backticks(`))
 */
int	is_quote(char c)
{
	return (c == DOUBLE_QUOTE || c == SINGLE_QUOTE);
}

int	is_unquoted_word_char(char c)
{
	return (!is_meta_char(c)
		&& !is_quote(c)
		&& !is_whitespace(c)
		&& c != '\0');
}
