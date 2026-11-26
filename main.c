#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <bsd/string.h>
#include <ctype.h>
#include "libft.h"

/*	******************************************************* */
/*	make													*/
/*	cc -Wall -Wextra -Werror main.c -L. -lbsd -lft -o test	*/
/*	./test													*/
/*															*/
/*	*******************************************************	*/

char	strmapiUpperEven(unsigned int i, char c)
{
	if (i % 2 == 0 && c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}

void	striteriUpperEven(unsigned int i, char *c)
{
	if (i % 2 == 0 && *c >= 'a' && *c <= 'z')
		*c -= 32;
}


int	g_lstdelCount = 0;
void	lstdelCount(void *content)
{
	g_lstdelCount++;
	free(content);
}

int	g_lstclearCount = 0;

void	lstclearCount(void *content)
{
	g_lstclearCount++;
	free(content);
}

int	g_lstiterCount = 0;

void	lstiterUpperFirst(void *content)
{
	char	*s = (char *)content;

	g_lstiterCount++;
	if (s[0] >= 'a' && s[0] <= 'z')
		s[0] -= 32;
}

int	g_lstmapCount = 0;

void	*lstmapUpper(void *content)
{
	char	*src = (char *)content;
	char	*dst = strdup(src);
	size_t	i = 0;

	if (!dst)
		return (NULL);
	g_lstmapCount++;
	while (dst[i])
	{
		if (dst[i] >= 'a' && dst[i] <= 'z')
			dst[i] -= 32;
		i++;
	}
	return (dst);
}

int	main(void)
{
	/* ---------- ft_isalpha ---------- */
	int	c = 'a';
	printf("isalpha base : %d\n", isalpha(c));
	printf("isalpha FT   : %d\n\n", ft_isalpha(c));

	/* ---------- ft_isdigit ---------- */
	c = '5';
	printf("isdigit base : %d\n", isdigit(c));
	printf("isdigit FT   : %d\n\n", ft_isdigit(c));

	/* ---------- ft_isalnum ---------- */
	c = '_';
	printf("isalnum base : %d\n", isalnum(c));
	printf("isalnum FT   : %d\n\n", ft_isalnum(c));

	/* ---------- ft_isascii ---------- */
	c = 200;
	printf("isascii base : %d\n", isascii(c));
	printf("isascii FT   : %d\n\n", ft_isascii(c));

	/* ---------- ft_isprint ---------- */
	c = ' ';
	printf("isprint base : %d\n", isprint(c));
	printf("isprint FT   : %d\n\n", ft_isprint(c));

	/* ---------- ft_strlen ---------- */
	char	strTest[] = "Libft 42 - strlen";
	printf("strlen base : %zu\n", strlen(strTest));
	printf("strlen FT   : %zu\n\n", ft_strlen(strTest));

	/* ---------- ft_memset ---------- */
	char	memsetBase[10] = "123456789";
	char	memsetFT[10] = "123456789";
	memset(memsetBase, 'X', 5);
	ft_memset(memsetFT, 'X', 5);
	printf("memset base : %s\n", memsetBase);
	printf("memset FT   : %s\n\n", memsetFT);

	/* ---------- ft_bzero ---------- */
	size_t	ibzeroBase = 0;
	char	bzeroBase[10] = "123456789";
	bzero(bzeroBase, 3);
	printf("bzero base	: ");
	while (ibzeroBase < sizeof(bzeroBase))
	{
		printf("%d ", bzeroBase[ibzeroBase]);
		ibzeroBase++;
	}
	printf("\n");
	
	size_t	ibzeroFT = 0;
	char	bzeroFT[10] = "123456789";
	ft_bzero(bzeroFT, 3);
	printf("bzero FT	: ");
	while (ibzeroFT < sizeof(bzeroFT))
	{
		printf("%d ", bzeroFT[ibzeroFT]);
		ibzeroFT++;
	}
	printf("\n\n");

	/* ---------- ft_memcpy ---------- */
	char	memcpySourceBase[] = "Libft 42 - memcpy";
	char	memcpyDestBase[8];
	memcpy(&memcpyDestBase, &memcpySourceBase, sizeof(memcpyDestBase) - 1);
	printf("memcpy base : %s\n", memcpyDestBase);

	char	memcpySourceFT[] = "Libft 42 - memcpy";
	char	memcpyDestFT[8];
	ft_memcpy(&memcpyDestFT, &memcpySourceFT, sizeof(memcpyDestFT) - 1);
	printf("memcpy FT   : %s\n\n", memcpyDestFT);

	/* ---------- ft_memmove ---------- */
	char	memmoveBase[] = "123456789";
	memmove(memmoveBase + 1, memmoveBase, 8);
	printf("memmove base : %s\n", memmoveBase);

	char	memmoveFT[] = "123456789";
	ft_memmove(memmoveFT + 1, memmoveFT, 8);
	printf("memmove FT   : %s\n\n", memmoveFT);

	/* ---------- ft_strlcpy ---------- */
	char	strlcpySrcBase[] = "Libft 42 - strlcpy";
	char	strlcpyBase[10] = "Hel";
	size_t	sizeStrlcpyBase = strlcpy(strlcpyBase, strlcpySrcBase, 5);
	printf("strlcpy base : %s | size = %zu\n", strlcpyBase, sizeStrlcpyBase);

	char	strlcpySrcFT[] = "Libft 42 - strlcpy";
	char	strlcpyFT[10] = "Hel";
	size_t	sizeStrlcpyFT = ft_strlcpy(strlcpyFT, strlcpySrcFT, 5);
	printf("strlcpy FT   : %s | size = %zu\n\n", strlcpyFT, sizeStrlcpyFT);

	/* ---------- ft_strlcat ---------- */
	char	strlcatSrcBase[] = "Libft 42 - strlcat";
	char	strlcatBase[] = "Hello ";
	size_t	sizeStrlcatBase = strlcat(strlcatBase, strlcatSrcBase, 12);
	printf("strlcat base : %s | size = %zu\n", strlcatBase, sizeStrlcatBase);
	
	char	strlcatSrcFT[] = "Libft 42 - strlcat";
	char	strlcatFT[] = "Hello ";
	size_t	sizeStrlcatFT = ft_strlcat(strlcatFT, strlcatSrcFT, 12);
	printf("strlcat FT   : %s | size = %zu\n\n", strlcatFT, sizeStrlcatFT);

	/* ---------- ft_toupper ---------- */
	int	upperChar = 'a';
	printf("toupper base : %c\n", toupper(upperChar));
	printf("toupper FT   : %c\n\n", ft_toupper(upperChar));

	/* ---------- ft_tolower ---------- */
	int	lowerChar = 'A';
	printf("tolower base : %c\n", tolower(lowerChar));
	printf("tolower FT   : %c\n\n", ft_tolower(lowerChar));

	/* ---------- ft_strchr ---------- */
	char	strchrStr[] = "Libft 42 - strchr";
	int		strchrC = '4';

	char	*strchrBase = strchr(strchrStr, strchrC);
	printf("strchr base : %s\n", strchrBase);
	
	char	*strchrFT = ft_strchr(strchrStr, strchrC);
	printf("strchr FT   : %s\n\n", strchrFT);

	/* ---------- ft_strrchr ---------- */
	char	strrchrStr[] = "Libft 42 - strrchr";
	int		strrchrC = '4';

	char	*strrchrBase = strrchr(strrchrStr, strrchrC);
	printf("strrchr base : %s\n", strrchrBase);

	char	*strrchrFT = ft_strrchr(strrchrStr, strrchrC);
	printf("strrchr FT   : %s\n\n", strrchrFT);

	/* ---------- ft_strncmp ---------- */
	char	strncmpS1[] = "Libft 42 - strncmp";
	char	strncmpS2[] = "Libft 42 - strncmp";
	size_t	strncmpN = 12;

	printf("strncmp base : %d\n", strncmp(strncmpS1, strncmpS2, strncmpN));
	printf("strncmp FT   : %d\n\n", ft_strncmp(strncmpS1, strncmpS2, strncmpN));

	/* ---------- ft_memchr ---------- */
	char	memchrStr[] = "Libft 42 - memchr";
	int		memchrC = '4';
	size_t	memchrN = 0;

	char	*memchrBase = memchr(memchrStr, memchrC, memchrN);
	printf("memchr base : %s\n", memchrBase);

	char	*memchrFT = ft_memchr(memchrStr, memchrC, memchrN);
	printf("memchr FT   : %s\n\n", memchrFT);

	/* ---------- ft_memcmp ---------- */
	char	memcmpS1[] = "Libft 42 - memcmp";
	char	memcmpS2[] = "Libft 42 - memcmp";
	size_t	memcmpN = 12;

	printf("memcmp base : %d\n", memcmp(memcmpS1, memcmpS2, memcmpN));
	printf("memcmp FT   : %d\n\n", ft_memcmp(memcmpS1, memcmpS2, memcmpN));

	/* ---------- ft_strnstr ---------- */
	char	strnstrBig[] = "Libft 42 - strnstr";
	char	strnstrLittle[] = "42";
	size_t	strnstrLen = 10;

	char	*strnstrBase = strnstr(strnstrBig, strnstrLittle, strnstrLen);
	printf("strnstr base : %s\n", strnstrBase);

	char	*strnstrFT = ft_strnstr(strnstrBig, strnstrLittle, strnstrLen);
	printf("strnstr FT   : %s\n\n", strnstrFT);

	/* ---------- ft_atoi ---------- */
	char	atoiStr[] = "123456789";

	printf("atoi base : %d\n", atoi(atoiStr));
	printf("atoi FT   : %d\n\n", ft_atoi(atoiStr));

	/* ---------- ft_calloc ---------- */
	size_t	callocCount = 5;
	size_t	callocSize = sizeof(int);

	int		*callocBase = calloc(callocCount, callocSize);
	size_t	iCallocBase = 0;
	printf("calloc base : ");
	while (iCallocBase < callocCount)
	{
		printf("%d ", callocBase[iCallocBase]);
		iCallocBase++;
	}
	printf("\n");

	int		*callocFT = ft_calloc(callocCount, callocSize);
	size_t	iCallocFT = 0;
	printf("calloc FT   : ");
	while (iCallocFT < callocCount)
	{
		printf("%d ", callocFT[iCallocFT]);
		iCallocFT++;
	}
	printf("\n\n");

	free(callocBase);
	free(callocFT);

	/* ---------- ft_strdup ---------- */
	char	strdupStr[] = "Libft 42 - strdup";

	char	*strdupBase = strdup(strdupStr);
	size_t	iStrdupBase = 0;
	printf("strdup base : %s | addr differente de src : %d\n", strdupBase, strdupBase != strdupStr);
	printf("octets      : ");
	while (iStrdupBase <= strlen(strdupStr))
	{
		printf("%d ", strdupBase[iStrdupBase]);
		iStrdupBase++;
	}
	printf("\n");

	char	*strdupFT = ft_strdup(strdupStr);
	size_t	iStrdupFT = 0;
	printf("strdup FT   : %s | addr differente de src : %d\n", strdupFT, strdupFT != strdupStr);
	printf("octets      : ");
	while (iStrdupFT <= strlen(strdupStr))
	{
		printf("%d ", strdupFT[iStrdupFT]);
		iStrdupFT++;
	}
	printf("\n\n");

	free(strdupBase);
	free(strdupFT);

	/* ---------- ft_substr ---------- */
	char			substrStr[] = "Libft 42 - substr";
	unsigned int	substrStart = 6;
	size_t			substrLen = 2;

	char	*substrFT = ft_substr(substrStr, substrStart, substrLen);
	printf("substr FT      : %s\n", substrFT);
	printf("substr attendu : 42\n\n");
	free(substrFT);

	/* ---------- ft_strjoin ---------- */
	char	strjoinS1[] = "Libft 42 - ";
	char	strjoinS2[] = "strjoin";

	char	*strjoinFT = ft_strjoin(strjoinS1, strjoinS2);
	printf("strjoin FT      : %s\n", strjoinFT);
	printf("strjoin attendu : Libft 42 - strjoin\n");
	printf("longueur        : %zu (attendu %zu)\n\n", strlen(strjoinFT), strlen(strjoinS1) + strlen(strjoinS2));
	free(strjoinFT);

	/* ---------- ft_strtrim ---------- */
	char	strtrimS1[] = "  \t Libft 42 - strtrim \t  ";
	char	strtrimSet[] = " \t";
	
	char	*strtrimFT = ft_strtrim(strtrimS1, strtrimSet);
	printf("strtrim FT      : %s\n", strtrimFT);
	printf("strtrim attendu : Libft 42 - strtrim\n\n");
	free(strtrimFT);

	/* ---------- ft_split ---------- */
	char	splitStr[] = "  Libft 42 - split  ";
	char	splitC = ' ';

	char	**splitFT = ft_split(splitStr, splitC);
	size_t	iSplitFT = 0;
	printf("split FT :\n");
	while (splitFT && splitFT[iSplitFT])
	{
		printf("  [%zu] %s\n", iSplitFT, splitFT[iSplitFT]);
		iSplitFT++;
	}
	printf("  [%zu] %s\n", iSplitFT, splitFT && splitFT[iSplitFT] == NULL ? "NULL" : "NOT NULL");
	printf("split attendu : [Libft] [42] [-] [split] puis NULL\n\n");

	iSplitFT = 0;
	while (splitFT && splitFT[iSplitFT])
	{
		free(splitFT[iSplitFT]);
		iSplitFT++;
	}
	free(splitFT);

	/* ---------- ft_itoa ---------- */
	int		itoaN = -42;

	char	*itoaFT = ft_itoa(itoaN);
	printf("itoa FT      : %s\n", itoaFT);
	printf("itoa attendu : -42\n\n");
	free(itoaFT);

	/* ---------- ft_strmapi ---------- */
	char	strmapiStr[] = "libft 42";

	char	*strmapiFT = ft_strmapi(strmapiStr, strmapiUpperEven);
	printf("strmapi FT      : %s\n", strmapiFT ? strmapiFT : "(null)");
	printf("strmapi attendu : LiBfT 42\n\n");
	free(strmapiFT);

	/* ---------- ft_striteri ---------- */
	char	striteriStr[] = "libft 42";

	ft_striteri(striteriStr, striteriUpperEven);
	printf("striteri FT      : %s\n", striteriStr);
	printf("striteri attendu : LiBfT 42\n\n");

	/* ---------- ft_lstnew ---------- */
	char	lstnewStr[] = "Libft 42 - lstnew";

	t_list	*lstnewFT = ft_lstnew(lstnewStr);
	printf("lstnew FT      : content = %s | next = %p\n", (char *)lstnewFT->content, (void *)lstnewFT->next);
	printf("lstnew attendu : content = Libft 42 - lstnew | next = (nil)\n");
	printf("meme adresse que la source : %d (attendu 1, pas de copie)\n\n", lstnewFT->content == lstnewStr);
	free(lstnewFT);


	/* ---------- ft_lstadd_front ---------- */
	char	lstaddStr1[] = "premier";
	char	lstaddStr2[] = "deuxieme";
	char	lstaddStr3[] = "troisieme";

	t_list	*lstaddFT = NULL;
	ft_lstadd_front(&lstaddFT, ft_lstnew(lstaddStr1));
	ft_lstadd_front(&lstaddFT, ft_lstnew(lstaddStr2));
	ft_lstadd_front(&lstaddFT, ft_lstnew(lstaddStr3));

	t_list	*lstaddCur = lstaddFT;
	size_t	iLstaddFT = 0;
	printf("lstadd_front FT :\n");
	while (lstaddCur)
	{
		printf("  [%zu] %s\n", iLstaddFT, (char *)lstaddCur->content);
		lstaddCur = lstaddCur->next;
		iLstaddFT++;
	}
	printf("lstadd_front attendu : troisieme - deuxieme - premier (ordre inverse d'ajout)\n\n");

	while (lstaddFT)
	{
		lstaddCur = lstaddFT->next;
		free(lstaddFT);
		lstaddFT = lstaddCur;
	}

	/* ---------- ft_lstsize ---------- */
	char	lstsizeStr1[] = "premier";
	char	lstsizeStr2[] = "deuxieme";
	char	lstsizeStr3[] = "troisieme";

	t_list	*lstsizeFT = NULL;
	printf("lstsize FT (liste vide) : %d | attendu : 0\n", ft_lstsize(lstsizeFT));

	ft_lstadd_front(&lstsizeFT, ft_lstnew(lstsizeStr1));
	printf("lstsize FT (1 element)  : %d | attendu : 1\n", ft_lstsize(lstsizeFT));

	ft_lstadd_front(&lstsizeFT, ft_lstnew(lstsizeStr2));
	ft_lstadd_front(&lstsizeFT, ft_lstnew(lstsizeStr3));
	printf("lstsize FT (3 elements) : %d | attendu : 3\n\n", ft_lstsize(lstsizeFT));

	t_list	*lstsizeCur = lstsizeFT;
	while (lstsizeFT)
	{
		lstsizeCur = lstsizeFT->next;
		free(lstsizeFT);
		lstsizeFT = lstsizeCur;
	}

	/* ---------- ft_lstlast ---------- */
	char	lstlastStr1[] = "premier";
	char	lstlastStr2[] = "deuxieme";
	char	lstlastStr3[] = "troisieme";

	t_list	*lstlastFT = NULL;
	t_list	*lstlastRes = ft_lstlast(lstlastFT);
	printf("lstlast FT (liste vide) : %p | attendu : (nil)\n", (void *)lstlastRes);

	ft_lstadd_front(&lstlastFT, ft_lstnew(lstlastStr1));
	lstlastRes = ft_lstlast(lstlastFT);
	printf("lstlast FT (1 element)  : %s | attendu : premier\n", (char *)lstlastRes->content);

	ft_lstadd_front(&lstlastFT, ft_lstnew(lstlastStr2));
	ft_lstadd_front(&lstlastFT, ft_lstnew(lstlastStr3));
	lstlastRes = ft_lstlast(lstlastFT);
	printf("lstlast FT (3 elements) : %s | attendu : premier (ajoute en premier, donc en queue)\n", (char *)lstlastRes->content);
	printf("lstlast next            : %p | attendu : (nil)\n", (void *)lstlastRes->next);
	printf("pas une copie           : %d | attendu : 1\n\n", lstlastRes->content == lstlastStr1);

	t_list	*lstlastCur = lstlastFT;
	while (lstlastFT)
	{
		lstlastCur = lstlastFT->next;
		free(lstlastFT);
		lstlastFT = lstlastCur;
	}

	/* ---------- ft_lstadd_back ---------- */
	char	lstbackStr1[] = "premier";
	char	lstbackStr2[] = "deuxieme";
	char	lstbackStr3[] = "troisieme";

	t_list	*lstbackFT = NULL;
	ft_lstadd_back(&lstbackFT, ft_lstnew(lstbackStr1));
	printf("lstadd_back FT (liste vide) : tete = %s | attendu : premier\n", (char *)lstbackFT->content);

	ft_lstadd_back(&lstbackFT, ft_lstnew(lstbackStr2));
	ft_lstadd_back(&lstbackFT, ft_lstnew(lstbackStr3));

	t_list	*lstbackCur = lstbackFT;
	size_t	iLstbackFT = 0;
	printf("lstadd_back FT :\n");
	while (lstbackCur)
	{
		printf("  [%zu] %s\n", iLstbackFT, (char *)lstbackCur->content);
		lstbackCur = lstbackCur->next;
		iLstbackFT++;
	}
	printf("lstadd_back attendu : premier - deuxieme - troisieme (ordre d'ajout)\n");
	printf("lstadd_back taille  : %d | attendu : 3\n", ft_lstsize(lstbackFT));
	printf("lstadd_back dernier : %s | attendu : troisieme\n", (char *)ft_lstlast(lstbackFT)->content);
	printf("dernier next        : %p | attendu : (nil)\n\n", (void *)ft_lstlast(lstbackFT)->next);

	while (lstbackFT)
	{
		lstbackCur = lstbackFT->next;
		free(lstbackFT);
		lstbackFT = lstbackCur;
	}

	/* ---------- ft_lstdelone ---------- */
	t_list	*lstdelFirst = ft_lstnew(strdup("premier"));
	t_list	*lstdelSecond = ft_lstnew(strdup("deuxieme"));
	lstdelFirst->next = lstdelSecond;

	printf("lstdelone avant : %s -> %s\n", (char *)lstdelFirst->content, (char *)lstdelFirst->next->content);

	g_lstdelCount = 0;
	ft_lstdelone(lstdelFirst, lstdelCount);
	printf("lstdelone del appele : %d fois | attendu : 1\n", g_lstdelCount);
	printf("lstdelone suivant    : %s | attendu : deuxieme\n\n", (char *)lstdelSecond->content);

	ft_lstdelone(lstdelSecond, free);

/* ---------- ft_lstclear ---------- */
	t_list	*lstclearFT = NULL;
	ft_lstadd_back(&lstclearFT, ft_lstnew(strdup("premier")));
	ft_lstadd_back(&lstclearFT, ft_lstnew(strdup("deuxieme")));
	ft_lstadd_back(&lstclearFT, ft_lstnew(strdup("troisieme")));

	printf("lstclear avant : taille = %d | attendu : 3\n", ft_lstsize(lstclearFT));

	g_lstclearCount = 0;
	ft_lstclear(&lstclearFT, lstclearCount);
	printf("lstclear del appele : %d fois | attendu : 3\n", g_lstclearCount);
	printf("lstclear liste      : %p | attendu : (nil)\n", (void *)lstclearFT);
	printf("lstclear taille     : %d | attendu : 0\n\n", ft_lstsize(lstclearFT));

	/* ---------- ft_lstiter ---------- */
	char	lstiterStr1[] = "premier";
	char	lstiterStr2[] = "deuxieme";
	char	lstiterStr3[] = "troisieme";

	t_list	*lstiterFT = NULL;
	ft_lstadd_back(&lstiterFT, ft_lstnew(lstiterStr1));
	ft_lstadd_back(&lstiterFT, ft_lstnew(lstiterStr2));
	ft_lstadd_back(&lstiterFT, ft_lstnew(lstiterStr3));

	g_lstiterCount = 0;
	ft_lstiter(lstiterFT, lstiterUpperFirst);

	t_list	*lstiterCur = lstiterFT;
	size_t	iLstiterFT = 0;
	printf("lstiter FT :\n");
	while (lstiterCur)
	{
		printf("  [%zu] %s\n", iLstiterFT, (char *)lstiterCur->content);
		lstiterCur = lstiterCur->next;
		iLstiterFT++;
	}
	printf("lstiter attendu : Premier - Deuxieme - Troisieme\n");
	printf("lstiter f appele : %d fois | attendu : 3\n", g_lstiterCount);
	printf("lstiter taille   : %d | attendu : 3 (la liste n'est pas modifiee)\n\n", ft_lstsize(lstiterFT));

	while (lstiterFT)
	{
		lstiterCur = lstiterFT->next;
		free(lstiterFT);
		lstiterFT = lstiterCur;
	}

	/* ---------- ft_lstmap ---------- */
	char	lstmapStr1[] = "premier";
	char	lstmapStr2[] = "deuxieme";
	char	lstmapStr3[] = "troisieme";

	t_list	*lstmapSrc = NULL;
	ft_lstadd_back(&lstmapSrc, ft_lstnew(lstmapStr1));
	ft_lstadd_back(&lstmapSrc, ft_lstnew(lstmapStr2));
	ft_lstadd_back(&lstmapSrc, ft_lstnew(lstmapStr3));

	g_lstmapCount = 0;
	t_list	*lstmapFT = ft_lstmap(lstmapSrc, lstmapUpper, free);

	t_list	*lstmapCur = lstmapFT;
	size_t	iLstmapFT = 0;
	printf("lstmap FT :\n");
	while (lstmapCur)
	{
		printf("  [%zu] %s\n", iLstmapFT, (char *)lstmapCur->content);
		lstmapCur = lstmapCur->next;
		iLstmapFT++;
	}
	printf("lstmap attendu : PREMIER - DEUXIEME - TROISIEME\n");
	printf("lstmap f appele   : %d fois | attendu : 3\n", g_lstmapCount);
	printf("lstmap taille     : %d | attendu : 3\n", ft_lstsize(lstmapFT));
	printf("lstmap originale  : %s - %s - %s | attendu : premier - deuxieme - troisieme (inchangee)\n",
		(char *)lstmapSrc->content, (char *)lstmapSrc->next->content, (char *)lstmapSrc->next->next->content);
	printf("lstmap nouveaux noeuds : %d | attendu : 1 (pas le meme noeud que la source)\n\n", lstmapFT != lstmapSrc);

	ft_lstclear(&lstmapFT, free);
	while (lstmapSrc)
	{
		lstmapCur = lstmapSrc->next;
		free(lstmapSrc);
		lstmapSrc = lstmapCur;
	}

	return (0);
}
