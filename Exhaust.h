class Exhaust : public Object {
public:
    Object* parent = nullptr;
    float length = 2.0f;
    float width  = 0.4f;
    float scroll = 0;
    bool  on     = false;

    void Think(float dt) override {
        if (!on) return;
        scroll += dt * 4.0f;          // animate
    }

    void Render() override {
        if (!on || !tex) return;
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);   // additive
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex);
        glDepthMask(GL_FALSE);

        float w = width * 0.5f;
        glBegin(GL_QUADS);
        glColor4f(1, 0.6f, 0.2f, 0.8f);
        glTexCoord2f(0, scroll);     glVertex3f(-w, 0, 0);
        glTexCoord2f(1, scroll);     glVertex3f( w, 0, 0);
        glTexCoord2f(1, scroll+1);   glVertex3f( w, -length, 0);
        glTexCoord2f(0, scroll+1);   glVertex3f(-w, -length, 0);
        glEnd();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
    // LoadTexture same as Starfield...
};
