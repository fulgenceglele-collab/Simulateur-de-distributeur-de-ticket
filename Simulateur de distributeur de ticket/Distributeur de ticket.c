#include <unistd.h>

#define NB_TYPES 4

typedef struct s_ticket
{
	char	*nom;
	int		prix;
	int		stock;
	int		vendus;
	int		offerts;
	int		bracelets;
	char	*avantage;
}	t_ticket;

typedef struct s_distrib
{
	t_ticket	tickets[NB_TYPES];
	int			caisse;
}	t_distrib;

/* ---------- utils ---------- */

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putstr(char *s)
{
	while (*s)
	{
		ft_putchar(*s);
		s++;
	}
}

void	ft_putnbr(int n)
{
	long	nb;

	nb = n;
	if (nb < 0)
	{
		ft_putchar('-');
		nb = -nb;
	}
	if (nb >= 10)
		ft_putnbr((int)(nb / 10));
	ft_putchar((nb % 10) + '0');
}

/* Affiche un prix avec separateur de milliers : 3 500 000 */
void	ft_putprix(int n)
{
	if (n >= 1000)
	{
		ft_putprix(n / 1000);
		ft_putchar(' ');
		ft_putchar((n / 100) % 10 + '0');
		ft_putchar((n / 10) % 10 + '0');
		ft_putchar(n % 10 + '0');
	}
	else
		ft_putnbr(n);
}

/* Retourne l'entier saisi, -1 si invalide, -2 si fin de fichier (Ctrl+D) */
int	ft_read_int(void)
{
	char	c;
	int		n;
	int		digits;
	int		valid;
	int		r;

	n = 0;
	digits = 0;
	valid = 1;
	r = read(0, &c, 1);
	while (r > 0 && c != '\n')
	{
		if (c >= '0' && c <= '9')
		{
			if (n > 100000000)
				valid = 0;
			else
				n = n * 10 + (c - '0');
			digits++;
		}
		else if (c != ' ')
			valid = 0;
		r = read(0, &c, 1);
	}
	if (r <= 0 && digits == 0)
		return (-2);
	if (!valid || digits == 0)
		return (-1);
	return (n);
}

/* ---------- stock ---------- */

void	set_ticket(t_ticket *t, char *nom, int prix, int stock)
{
	t->nom = nom;
	t->prix = prix;
	t->stock = stock;
	t->vendus = 0;
	t->offerts = 0;
}

void	init_distrib(t_distrib *d)
{
	set_ticket(&d->tickets[0], "Standard", 10000, 100);
	d->tickets[0].bracelets = 0;
	d->tickets[0].avantage = "Village Amazone, food court & bars";
	set_ticket(&d->tickets[1], "Premium", 50000, 20);
	d->tickets[1].bracelets = 1;
	d->tickets[1].avantage = "Proximite scene, Village VIP, entree rapide";
	set_ticket(&d->tickets[2], "VIP", 150000, 10);
	d->tickets[2].bracelets = 1;
	d->tickets[2].avantage = "VIP Tent, resto & boissons jusqu'a 22h, entree prioritaire";
	set_ticket(&d->tickets[3], "Elite Lounge", 3500000, 3);
	d->tickets[3].bracelets = 10;
	d->tickets[3].avantage = "Lounge prive panoramique, bouteilles, hote dedie, pack merch";
	d->caisse = 0;
}

void	afficher_stocks(t_distrib *d)
{
	int	i;

	ft_putstr("\n--- Pass disponibles (acces 2 jours) ---\n");
	i = 0;
	while (i < NB_TYPES)
	{
		ft_putnbr(i + 1);
		ft_putstr(" - ");
		ft_putstr(d->tickets[i].nom);
		if (d->tickets[i].bracelets > 1)
		{
			ft_putstr(" (pour ");
			ft_putnbr(d->tickets[i].bracelets);
			ft_putstr(" personnes)");
		}
		ft_putstr(" : ");
		ft_putprix(d->tickets[i].prix);
		ft_putstr(" FCFA ");
		if (d->tickets[i].stock == 0)
			ft_putstr("[COMPLET - SOLD OUT]");
		else
		{
			ft_putstr("[stock : ");
			ft_putnbr(d->tickets[i].stock);
			ft_putstr("]");
		}
		ft_putstr("\n     ");
		ft_putstr(d->tickets[i].avantage);
		ft_putstr("\n");
		i++;
	}
}

/* ---------- achat ---------- */

void	imprimer_pass(t_ticket *t, int numero, int offert)
{
	ft_putstr("+------------------------------------------+\n");
	ft_putstr("| DISTRIBUTEUR DE TICKET - PASS ");
	ft_putstr(t->nom);
	ft_putstr(" #");
	ft_putnbr(numero);
	ft_putstr("\n| Acces : 2 jours");
	if (t->bracelets > 0)
	{
		ft_putstr("\n| Bracelet(s) : ");
		ft_putnbr(t->bracelets);
	}
	if (offert)
		ft_putstr("\n| OFFERT - EYA CARE");
	else
	{
		ft_putstr("\n| Prix : ");
		ft_putprix(t->prix);
		ft_putstr(" FCFA");
	}
	ft_putstr("\n+------------------------------------------+\n");
}

int	choisir_type(t_distrib *d)
{
	int	type;

	afficher_stocks(d);
	ft_putstr("Pass souhaite (1-4, 0 pour annuler) : ");
	type = ft_read_int();
	if (type == 0)
		ft_putstr("Achat annule.\n");
	else if (type < 1 || type > NB_TYPES)
	{
		ft_putstr("Erreur : pass invalide.\n");
		return (0);
	}
	else if (d->tickets[type - 1].stock == 0)
	{
		ft_putstr("Ce pass est COMPLET (sold out).\n");
		return (0);
	}
	return (type);
}

void	acheter_ticket(t_distrib *d)
{
	t_ticket	*t;
	int			type;
	int			qte;
	int			total;
	int			paye;

	type = choisir_type(d);
	if (type < 1)
		return ;
	t = &d->tickets[type - 1];
	ft_putstr("Quantite : ");
	qte = ft_read_int();
	if (qte < 1)
	{
		ft_putstr("Erreur : quantite invalide.\n");
		return ;
	}
	if (qte > t->stock)
	{
		ft_putstr("Erreur : stock insuffisant.\n");
		return ;
	}
	total = qte * t->prix;
	ft_putstr("Total a payer : ");
	ft_putprix(total);
	ft_putstr(" FCFA\nMontant donne : ");
	paye = ft_read_int();
	if (paye < total)
	{
		ft_putstr("Paiement insuffisant, achat refuse.\n");
		return ;
	}
	t->stock -= qte;
	t->vendus += qte;
	d->caisse += total;
	while (qte-- > 0)
		imprimer_pass(t, t->vendus + t->offerts - qte, 0);
	ft_putstr("Monnaie rendue : ");
	ft_putprix(paye - total);
	ft_putstr(" FCFA\n");
	ft_putstr("Merci pour votre achat !\n");
}

/* ---------- EYA CARE ---------- */

void	eya_care(t_distrib *d)
{
	t_ticket	*t;
	int			reponse;

	t = &d->tickets[0];
	ft_putstr("\n--- EYA CARE ---\n");
	ft_putstr("Donnez une journee pour une action solidaire, ecologique\n");
	ft_putstr("ou communautaire et recevez un pass Standard en echange.\n");
	if (t->stock < 1)
	{
		ft_putstr("Plus de pass Standard disponible (COMPLET).\n");
		return ;
	}
	ft_putstr("Vous vous engagez ? (1 = oui, 0 = non) : ");
	reponse = ft_read_int();
	if (reponse != 1)
	{
		ft_putstr("Inscription annulee.\n");
		return ;
	}
	t->stock--;
	t->offerts++;
	imprimer_pass(t, t->vendus + t->offerts, 1);
	ft_putstr("Bienvenue, EYA'ctivist ! Vous agissez, vous celebrez.\n");
}

/* ---------- caisse ---------- */

void	bilan_caisse(t_distrib *d)
{
	int	i;

	ft_putstr("\n--- Bilan de caisse ---\n");
	i = 0;
	while (i < NB_TYPES)
	{
		ft_putstr(d->tickets[i].nom);
		ft_putstr(" : ");
		ft_putnbr(d->tickets[i].vendus);
		ft_putstr(" vendu(s), ");
		ft_putnbr(d->tickets[i].offerts);
		ft_putstr(" offert(s), recette ");
		ft_putprix(d->tickets[i].vendus * d->tickets[i].prix);
		ft_putstr(" FCFA\n");
		i++;
	}
	ft_putstr("TOTAL EN CAISSE : ");
	ft_putprix(d->caisse);
	ft_putstr(" FCFA\n");
}

/* ---------- menu ---------- */

void	afficher_menu(void)
{
	ft_putstr("\n===== DISTRIBUTEUR DE TICKET =====\n");
	ft_putstr("1. Consulter les pass, prix et stocks\n");
	ft_putstr("2. Acheter un pass\n");
	ft_putstr("3. EYA CARE (pass offert contre une action)\n");
	ft_putstr("4. Bilan de caisse\n");
	ft_putstr("5. Quitter\n");
	ft_putstr("Votre choix : ");
}

/* ---------- main ---------- */

int	main(void)
{
	t_distrib	d;
	int			choix;

	init_distrib(&d);
	while (1)
	{
		afficher_menu();
		choix = ft_read_int();
		if (choix == -2 || choix == 5)
			break ;
		if (choix == 1)
			afficher_stocks(&d);
		else if (choix == 2)
			acheter_ticket(&d);
		else if (choix == 3)
			eya_care(&d);
		else if (choix == 4)
			bilan_caisse(&d);
		else
			ft_putstr("Choix invalide, reessayez.\n");
	}
	bilan_caisse(&d);
	ft_putstr("Merci et a bientot !\n");
	return (0);
}
