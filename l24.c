/**
 * @file l24.c  24-bit Linear PCM Audio Codec (RFC 3190)
 */
#include <re.h>
#include <rem.h>
#include <baresip.h>


static int encode(struct auenc_state *aes, bool *marker, uint8_t *buf,
		  size_t *len, int fmt, const void *sampv, size_t sampc)
{
	const uint8_t *src = sampv;
	size_t i;
	(void)aes;
	(void)marker;

	if (!buf || !len || !sampv)
		return EINVAL;

	if (fmt != AUFMT_S24_3LE)
		return ENOTSUP;

	if (*len < sampc * 3)
		return ENOMEM;

	/* Convert 24-bit Little-Endian (S24_3LE) to Network Big-Endian (RFC 3190) */
	for (i = 0; i < sampc; i++) {
		buf[i * 3 + 0] = src[i * 3 + 2];
		buf[i * 3 + 1] = src[i * 3 + 1];
		buf[i * 3 + 2] = src[i * 3 + 0];
	}

	*len = sampc * 3;

	return 0;
}


static int decode(struct audec_state *ads, int fmt, void *sampv,
		  size_t *sampc, bool marker, const uint8_t *buf, size_t len)
{
	uint8_t *dst = sampv;
	size_t i, count;
	(void)ads;
	(void)marker;

	if (!sampv || !sampc || !buf)
		return EINVAL;

	if (fmt != AUFMT_S24_3LE)
		return ENOTSUP;

	if (len % 3 != 0)
		return EBADMSG;

	count = len / 3;
	if (*sampc < count)
		return ENOMEM;

	/* Convert Network Big-Endian (RFC 3190) back to 24-bit Little-Endian */
	for (i = 0; i < count; i++) {
		dst[i * 3 + 0] = buf[i * 3 + 2];
		dst[i * 3 + 1] = buf[i * 3 + 1];
		dst[i * 3 + 2] = buf[i * 3 + 0];
	}

	*sampc = count;

	return 0;
}


static struct aucodec l24v[] = {
	{
		.name      = "L24",
		.srate     = 96000,
		.crate     = 96000,
		.ch        = 2,
		.pch       = 2,
		.enc_fmt   = AUFMT_S24_3LE,
		.dec_fmt   = AUFMT_S24_3LE,
		.ench      = encode,
		.dech      = decode,
	},
	{
		.name      = "L24",
		.srate     = 48000,
		.crate     = 48000,
		.ch        = 2,
		.pch       = 2,
		.enc_fmt   = AUFMT_S24_3LE,
		.dec_fmt   = AUFMT_S24_3LE,
		.ench      = encode,
		.dech      = decode,
	},
};


static int module_init(void)
{
	size_t i;

	for (i = 0; i < RE_ARRAY_SIZE(l24v); i++)
		aucodec_register(baresip_aucodecl(), &l24v[i]);

	return 0;
}


static int module_close(void)
{
	size_t i;

	for (i = 0; i < RE_ARRAY_SIZE(l24v); i++)
		aucodec_unregister(&l24v[i]);

	return 0;
}


EXPORT_SYM const struct mod_export DECL_EXPORTS(l24) = {
	"l24",
	"codec",
	module_init,
	module_close
};
