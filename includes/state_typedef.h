#ifndef STATE_TYPEDEF_H
# define STATE_TYPEDEF_H

typedef struct s_token		t_token;
typedef struct s_command	t_command;

typedef void				*(*t_lexer_state)(t_token **lexer_data,
				char *input, int *const i);
typedef void				*(*t_parser_state)(t_token **lexer_data,
				t_command *command);

#endif