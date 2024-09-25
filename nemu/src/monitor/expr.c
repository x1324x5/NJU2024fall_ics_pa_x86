#include "nemu.h"
#include "cpu/reg.h"
#include "memory/memory.h"

#include <stdlib.h>

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <sys/types.h>
#include <regex.h>

enum
{
	NOTYPE = 256,
	EQ,
	NUM,
	REG,
	SYMB,
    HEX,
    SL,
    SR,
    LEQ,
    GEQ,
    DEREF,
    NEQ,
    AND,
    OR,
    NEG,
	/* TODO: Add more token types */

};

static struct rule
{
	char *regex;
	int token_type;
} rules[] = {

	/* TODO: Add more rules.
	 * Pay attention to the precedence level of different rules.
	 */

	{" +", NOTYPE}, // white space
	{"\\+", '+'},
	{"\\-",'-'},
	{"==",EQ},
	{"!=",NEQ},
	{"0[xX][0-9a-fA-F]+",HEX},
	{"[0-9]+",NUM},
	{"\\$e[a,b,c,d]x",REG},
	{"\\$e[s,b]p",REG},
	{"\\$e[d,s]i",REG},
	{"[a-zA-Z]+[a-zA-Z0-9_]*",SYMB},
	{"\\*",'*'},
	{"/",'/'},
	{"%",'%'},
	{"\\(",'('},
	{"\\)",')'},
	{"<<",SL},
	{">>",SR},
	{"<=",LEQ},
	{">=",GEQ},
	{"<",'<'},
	{">",'>'},
	{"&&",AND},
    {"\\|\\|",OR},
    {"&",'&'},
    {"\\|",'|'},
    {"\\^",'^'},
	{"!",'!'},
	{"~",'~'}
};

#define NR_REGEX (sizeof(rules) / sizeof(rules[0]))

static regex_t re[NR_REGEX];

/* Rules are used for more times.
 * Therefore we compile them only once before any usage.
 */
void init_regex()
{
	int i;
	char error_msg[128];
	int ret;

	for (i = 0; i < NR_REGEX; i++)
	{
		ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
		if (ret != 0)
		{
			regerror(ret, &re[i], error_msg, 128);
			assert(ret != 0);
		}
	}
}

typedef struct token
{
	int type;
	char str[32];
} Token;

Token tokens[32];
int nr_token;

uint32_t symbol(char *sym,bool *success);
bool check_parentheses(int p,int q){
    if(tokens[p].type!='(' || tokens[q].type!=')')
        return false;
    int brs=1;
    for(int i=p+1;i<=q;++i){
        if(tokens[i].type=='(')
            brs++;
        else if(tokens[i].type==')')
            brs--;
        if(i!=q && brs==0){
            return false;
        }
    }
    return brs==0;
}
static bool make_token(char *e)
{
	int position = 0;
	int i;
	regmatch_t pmatch;

	nr_token = 0;

	while (e[position] != '\0')
	{
		/* Try all rules one by one. */
		for (i = 0; i < NR_REGEX; i++)
		{
			if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0)
			{
				char *substr_start = e + position;
				int substr_len = pmatch.rm_eo;

				printf("match regex[%d] at position %d with len %d: %.*s\n", i, position, substr_len, substr_len, substr_start);
				position += substr_len;

				/* TODO: Now a new token is recognized with rules[i]. 
				 * Add codes to perform some actions with this token.
				 */

				switch (rules[i].token_type)
				{
				case NOTYPE:
				    break;
				case NUM:
    				tokens[nr_token].type=NUM;
    				strncpy(tokens[nr_token].str,substr_start,substr_len);
    				tokens[nr_token].str[substr_len]='\0';
    				nr_token++;
    				break;
				
				case HEX:
				    tokens[nr_token].type=HEX;
    				strncpy(tokens[nr_token].str,substr_start,substr_len);
    				tokens[nr_token].str[substr_len]='\0';
    				nr_token++;
    				break;
    			case REG:
    			    tokens[nr_token].type=REG;
    				strncpy(tokens[nr_token].str,substr_start,substr_len);
    				tokens[nr_token].str[substr_len]='\0';
    				nr_token++;
    				break;
    			case SYMB:
    			    tokens[nr_token].type=SYMB;
    				strncpy(tokens[nr_token].str,substr_start,substr_len);
    				tokens[nr_token].str[substr_len]='\0';
    				nr_token++;
    				break;
				default:
					tokens[nr_token].type = rules[i].token_type;
					nr_token++;
				}

				break;
			}
		}

		if (i == NR_REGEX)
		{
			printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
			return false;
		}
	}

	return true;
}
int priority(int type){
    switch(type){
        case OR: return 1;
        case AND: return 2;
        case '|': return 3:
        case '^': return 4;
        case '&': return 5;
        case EQ:
        case NEQ: return 6;
        case '<':
        case '>':
        case LEQ:
        case GEQ: return 7;
        case SL:
        case SR: return 8;
        case '+':
        case '-': return 9;
        case '*':
        case '/':
        case '%': return 10;
        case DEREF:
        case '!':
        case '~':
        case NEG: return 11;
        default: return 12;
    }
}
int domain_op(int p,int q){
    int min_pri=13;
    int op=-1;
    int lev=0;
    for(int i=q;i>=p;i--){
        if(tokens[i].type=='('){
            lev++;
        }
        else if (tokens[i].type==')'){
            lev--;
        }
        else if(lev==0){
            if(priority(i)<min_pri){
                min_pri=priority(i);
                op=i;
            }
        }
    }
    return op;
}
uint32_t eval(int p,int q,bool *success){
    if (p>q ||success==false){
        return 0;
    }
    else if (p==q){
        uint32_t ans=0;
        if(tokens[p].type==HEX){
            sscanf(tokens[p].str,"%x",&ans);
            return ans;
        }
        else if (tokens[p].type==NUM){
            sscanf(tokens[p].str,"%d",&ans);
            return ans;
        }
        else if (tokens[p].type==REG){
            if(tokens[p].str[2]=='a')
                return cpu.eax;
            else if(tokens[p].str[2]=='b' && tokens[p].str[3]=='x')
                return cpu.ebx;
            else if(tokens[p].str[2]=='c')
                return cpu.ecx;
            else if(tokens[p].str[2]=='d' && tokens[p].str[3]=='x')
                return cpu.edx;
            else if(tokens[p].str[2]=='s' && tokens[p].str[3]=='i')
                return cpu.esi;
            else if(tokens[p].str[2]=='d' && tokens[p].str[3]=='i')
                return cpu.edi;
            else if(tokens[p].str[2]=='s' && tokens[p].str[3]=='p')
                return cpu.esp;
            else if(tokens[p].str[2]=='b' && tokens[p].str[3]=='p')
                return cpu.ebp;
            else
                return cpu.eip;
        }
        else
            return symbol(tokens[p].str,success);
    }
    else if(check_parentheses(p,q)){
        return eval(p+1,q-1,success);
    }
    else{
        int op=domain_op(p,q);
        if(op==-1){
            *success=false;
            return 0;
        }
        if(tokens[op].type==NEG){
            return -eval(op+1,q,success);
        }
        else if(tokens[op].type==DEREF){
            return vaddr_read(eval(op+1,q,success),0x0,4);
        }
        else if(tokens[op].type=='!'){
            return !eval(op+1,q,success);
        }
        else if(tokens[op].type=='~'){
            return ~eval(op+1,q,success);
        }
        uint32_t val1=eval(p,op-1,success);
        uint32_t val2=eval(op+1,q,success);
        switch(tokens[op].type){
            case '+': return val1+val2;
            case '-': return val1-val2;
            case '*': return val1*val2;
            case '/':
                if(val2==0){
                    *success=false;
                    return 0;
                }
                return val1/val2;
            case '%':
                if(val2==0){
                    *success=false;
                    return 0;
                }
                return val1%val2;
            case EQ: return val1==val2;
            case NEQ: return val1!=val2;
            case AND: return val1&&val2;
            case OR: return val1||val2;
            case '<': return val1<val2;
            case '>': return val1>val2;
            case LEQ: return val1<=val2;
            case GEQ: return val1>=val2;
            case SL: return val1<<val2;
            case SR: return val1>>val2;
            case '&': return val1 &val2;
            case '|':return val1|val2;
            case '^': return val1^val2;
            case NEG:
            case DEREF:
            default:
                *success=false;
                return 0;
        }
    }
}
bool check(int i){
    return tokens[i].type=='(' || tokens[i].type==EQ || tokens[i].type==NEQ || tokens[i].type=='*' || tokens[i].type=='/' || tokens[i].type=='%' || tokens[i].type==SL || tokens[i].type==SR || tokens[i].type==LEQ || tokens[i].type== GEQ || tokens[i].type=='<' || tokens[i].type=='>' || tokens[i].type== AND || tokens[i].type== OR || tokens[i].type=='&' || tokens[i].type=='|' || tokens[i].type=='^';
}
uint32_t expr(char *e, bool *success)
{
	if (!make_token(e))
	{
		*success = false;
		return 0;
	}
    
    for(int i = 0; i < nr_token; i ++) {
        if(tokens[i].type=='*' && (i==0 ||check(i))){
            tokens[i].type=DEREF;
        }
        if (tokens[i].type=='-' &&(i==0 ||check(i))){
            tokens[i].type=NEG;
        }
    }
    
	return eval(0,nr_token-1,success);
}
